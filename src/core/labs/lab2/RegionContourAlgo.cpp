#include "RegionContourAlgo.h"

#include <algorithm>
#include <cmath>
#include <limits>

#include "core/labs/lab2/Lab2Algo.h"

namespace {

constexpr int kBisectionIterations = 10;

struct Interval
{
    double left = 0.0;
    double right = 0.0;
};

bool insideAt(const QString &expression, double x, double y)
{
    bool inside = false;
    QString error;
    return Lab2Algo::evaluateExpression(expression, x, y, inside, error) && inside;
}

// Уточнение границы интервала на фиксированной строке. Один конец заведомо
// внутри области, другой — снаружи; за 10 делений пополам получаем точность
// заметно лучше пикселя при любом разумном масштабе.
double refineBoundary(const QString &expression, double insideX, double outsideX, double y)
{
    double low = std::min(insideX, outsideX);
    double high = std::max(insideX, outsideX);
    const bool lowInside = insideAt(expression, low, y);

    for (int i = 0; i < kBisectionIterations; ++i) {
        const double middle = (low + high) * 0.5;
        if (!std::isfinite(middle)) {
            break;
        }
        if (insideAt(expression, middle, y) == lowInside) {
            low = middle;
        } else {
            high = middle;
        }
    }
    return (low + high) * 0.5;
}

QVector<Interval> scanRow(const QString &expression, double y,
                          double xMin, double xMax, int columns)
{
    QVector<Interval> intervals;
    const double step = (xMax - xMin) / static_cast<double>(columns - 1);

    bool inInterval = false;
    double start = xMin;
    double lastInside = xMin;
    double previousX = xMin;

    for (int ix = 0; ix < columns; ++ix) {
        const double x = xMin + step * ix;
        const bool inside = insideAt(expression, x, y);

        if (inside && !inInterval) {
            start = ix == 0 ? xMin : refineBoundary(expression, x, previousX, y);
            inInterval = true;
        }
        if (inside) {
            lastInside = x;
        } else if (inInterval) {
            Interval interval;
            interval.left = start;
            interval.right = ix == columns - 1
                                 ? xMax
                                 : refineBoundary(expression, lastInside, x, y);
            intervals.append(interval);
            inInterval = false;
        }
        previousX = x;
    }

    if (inInterval) {
        intervals.append({ start, xMax });
    }

    // Дискретизация может разбить одну полосу микро-разрывом: склеиваем его.
    QVector<Interval> merged;
    for (const Interval &interval : intervals) {
        if (!merged.isEmpty() && interval.left - merged.last().right < step * 1.5) {
            merged.last().right = interval.right;
        } else {
            merged.append(interval);
        }
    }
    return merged;
}

// Ищем полосу, которая на предыдущей строке была ближе всего к текущему
// интервалу. Это позволяет не соединять несвязанные части области.
int findBand(const QVector<RegionBand> &bands, const Interval &interval,
             const QVector<bool> &matched)
{
    int best = -1;
    double bestDistance = std::numeric_limits<double>::max();
    for (int i = 0; i < bands.size(); ++i) {
        if (matched[i] || bands[i].upper.isEmpty() || bands[i].lower.isEmpty()) {
            continue;
        }
        const double previousLeft = bands[i].lower.last().x();
        const double previousRight = bands[i].upper.last().x();
        if (previousLeft > interval.right || previousRight < interval.left) {
            continue;
        }
        const double distance = std::abs((previousLeft + previousRight) * 0.5
                                         - (interval.left + interval.right) * 0.5);
        if (distance < bestDistance) {
            bestDistance = distance;
            best = i;
        }
    }
    return best;
}

void appendInterval(RegionBand &band, const Interval &interval, double y)
{
    band.upper.append(QPointF(interval.right, y));
    band.lower.append(QPointF(interval.left, y));
}

bool expressionHasStrictComparison(const QString &expression)
{
    bool inQuote = false;
    QChar quote;
    bool hasStrict = false;
    bool hasNonstrict = false;
    for (int i = 0; i < expression.size(); ++i) {
        const QChar ch = expression.at(i);
        if (ch == QLatin1Char('"') || ch == QLatin1Char('\'')) {
            if (!inQuote) {
                inQuote = true;
                quote = ch;
            } else if (ch == quote) {
                inQuote = false;
            }
            continue;
        }
        if (inQuote) {
            continue;
        }
        if (ch == QLatin1Char('<') || ch == QLatin1Char('>')) {
            const QChar next = i + 1 < expression.size() ? expression.at(i + 1) : QChar();
            if (next == QLatin1Char('=') || next == ch) {
                hasNonstrict = true;
            } else {
                hasStrict = true;
            }
        }
    }
    // Смешанные выражения (||, &&) рисуем сплошной границей: иначе пунктир
    // появится и у нестрогих частей. Чисто строгие — пунктиром, как в Desmos.
    return hasStrict && !hasNonstrict;
}

} // namespace

bool RegionContourAlgo::hasStrictBoundary(const QString &expression)
{
    return expressionHasStrictComparison(expression);
}

RegionScanResult RegionContourAlgo::scan(const RegionScanRequest &request)
{
    RegionScanResult result;
    result.dashedBorder = hasStrictBoundary(request.expression);
    if (request.expression.trimmed().isEmpty()
        || request.xMin >= request.xMax || request.yMin >= request.yMax) {
        return result;
    }

    const int rows = std::max(2, request.rows);
    const int columns = std::max(2, request.columns);
    const double yStep = (request.yMax - request.yMin) / static_cast<double>(rows - 1);

    QVector<RegionBand> active;
    for (int row = 0; row < rows; ++row) {
        const double y = request.yMin + yStep * row;
        const QVector<Interval> intervals =
            scanRow(request.expression, y, request.xMin, request.xMax, columns);

        QVector<bool> matchedInterval(intervals.size(), false);
        QVector<bool> matchedBand(active.size(), false);

        for (int i = 0; i < intervals.size(); ++i) {
            const int bandIndex = findBand(active, intervals[i], matchedBand);
            if (bandIndex >= 0) {
                appendInterval(active[bandIndex], intervals[i], y);
                matchedBand[bandIndex] = true;
                matchedInterval[i] = true;
            }
        }

        for (int i = 0; i < intervals.size(); ++i) {
            if (matchedInterval[i]) {
                continue;
            }
            RegionBand band;
            appendInterval(band, intervals[i], y);
            active.append(band);
            matchedBand.append(true);
        }

        for (int i = active.size() - 1; i >= 0; --i) {
            if (!matchedBand[i]) {
                result.bands.append(active.takeAt(i));
            }
        }
    }

    for (RegionBand &band : active) {
        result.bands.append(band);
    }
    return result;
}
