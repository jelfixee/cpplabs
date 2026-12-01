#include "PiecewiseAlgo.h"

#include <QtMath>

#include <algorithm>
#include <cmath>
#include <limits>

#include <QVariantMap>

#include "core/parser/ParserService.h"

namespace {
constexpr double kPi = 3.14159265358979323846;

// ParserService сообщает о нефинитном результате (0/0, inf) отдельной ошибкой.
// Такая точка не является синтаксической ошибкой: её нужно показать в таблице
// как «не определено», не прерывая весь расчёт.
bool isUndefinedError(const QString &error)
{
    return error.contains(QStringLiteral("finite"), Qt::CaseInsensitive);
}

int segmentIndexFor(double x, const QVector<PiecewiseRange> &ranges)
{
    for (int i = 0; i < ranges.size(); ++i) {
        const bool last = i == ranges.size() - 1;
        if (x >= ranges[i].left && (x < ranges[i].right || (last && x <= ranges[i].right))) {
            return i;
        }
    }
    return -1;
}
} // namespace

double PiecewiseAlgo::f(double x)
{
    if (x >= -2.0 * kPi && x < -kPi) {
        return kPi * std::sin(x);
    }
    if (x >= -kPi && x < kPi) {
        return kPi - std::abs(x);
    }
    if (x >= kPi && x <= 2.0 * kPi) {
        return kPi * std::pow(std::sin(x), 3);
    }
    return std::numeric_limits<double>::quiet_NaN();
}

QVector<QVector<QPointF>> PiecewiseAlgo::sampleSegments(int samples)
{
    if (samples < 2) {
        samples = 2;
    }

    const QVector<PiecewiseRange> ranges = defaultRanges();
    const int perSegment = std::max(2, samples / 3);
    QVector<QVector<QPointF>> segments;
    segments.reserve(ranges.size());

    for (int i = 0; i < ranges.size(); ++i) {
        QVector<QPointF> points;
        points.reserve(perSegment);
        const bool includeEnd = i == ranges.size() - 1;
        for (int j = 0; j < perSegment; ++j) {
            const double t = static_cast<double>(j) / static_cast<double>(perSegment - 1);
            double x = ranges[i].left + (ranges[i].right - ranges[i].left) * t;
            if (!includeEnd && j == perSegment - 1) {
                x = std::nextafter(x, ranges[i].left);
            }
            const double y = f(x);
            if (std::isfinite(y)) {
                points.append(QPointF(x, y));
            }
        }
        segments.append(points);
    }
    return segments;
}

QStringList PiecewiseAlgo::defaultFunctions()
{
    return { QStringLiteral("pi*sin(x)"), QStringLiteral("pi-abs(x)"), QStringLiteral("pi*sin(x)^3") };
}

QVector<PiecewiseRange> PiecewiseAlgo::defaultRanges()
{
    return { { -2.0 * kPi, -kPi }, { -kPi, kPi }, { kPi, 2.0 * kPi } };
}

QVector<QVector<QPointF>> PiecewiseAlgo::sampleSegmentsWithFunctions(const QStringList &expressions,
                                                                      int samples,
                                                                      QString *error)
{
    if (error) {
        error->clear();
    }

    const QStringList functions = expressions.size() == 3 ? expressions : defaultFunctions();
    if (samples < 2) {
        samples = 2;
    }

    const QVector<PiecewiseRange> ranges = defaultRanges();
    const int perSegment = std::max(2, samples / 3);

    QVector<QVector<QPointF>> segments;
    segments.reserve(3);
    for (int segment = 0; segment < 3; ++segment) {
        QVector<QPointF> points;
        points.reserve(perSegment);
        const bool includeEnd = segment == 2;
        for (int i = 0; i < perSegment; ++i) {
            const double t = static_cast<double>(i) / static_cast<double>(perSegment - 1);
            double x = ranges[segment].left
                     + (ranges[segment].right - ranges[segment].left) * t;
            if (!includeEnd && i == perSegment - 1) {
                x = std::nextafter(x, ranges[segment].left);
            }

            double y = std::numeric_limits<double>::quiet_NaN();
            QString pointError;
            if (!evaluateAt(functions.at(segment), x, y, &pointError)) {
                if (error && !isUndefinedError(pointError)) {
                    *error = QStringLiteral("Участок %1: %2").arg(segment + 1).arg(pointError);
                }
                return {};
            }
            points.append(QPointF(x, y));
        }
        segments.append(points);
    }
    return segments;
}

bool PiecewiseAlgo::evaluateAt(const QString &expression, double x, double &y, QString *error)
{
    y = std::numeric_limits<double>::quiet_NaN();
    if (error) {
        error->clear();
    }

    QVariantMap vars;
    vars.insert(QStringLiteral("x"), x);
    bool ok = false;
    QString parseError;
    // Парсер не потокобезопасен: у каждого потока свой экземпляр.
    thread_local ParserService parser;
    const double value = parser.eval(expression, vars, ok, parseError);
    if (!ok) {
        if (error) {
            *error = parseError;
        }
        return false;
    }
    y = value;
    return true;
}

PiecewiseEvaluation PiecewiseAlgo::evaluate(const QStringList &expressions,
                                            const QVector<PiecewiseRange> &ranges,
                                            int samples)
{
    PiecewiseEvaluation result;
    if (expressions.size() != 3 || ranges.size() != 3) {
        result.error = QStringLiteral("Нужно задать три функции и три отрезка");
        return result;
    }
    if (ranges.first().left >= ranges.last().right) {
        result.error = QStringLiteral("Правая граница должна быть больше левой");
        return result;
    }

    samples = std::clamp(samples, 2, 10000);
    result.segments.resize(ranges.size());
    const double from = ranges.first().left;
    const double to = ranges.last().right;

    // Таблица: арифметическая прогрессия от самой левой до самой правой границы.
    for (int i = 0; i < samples; ++i) {
        const double x = from + (to - from) * static_cast<double>(i) / static_cast<double>(samples - 1);
        PiecewiseTableRow row;
        row.x = x;
        row.kind = QStringLiteral("normal");

        const int segment = segmentIndexFor(x, ranges);
        if (segment < 0) {
            row.kind = QStringLiteral("undefined");
            row.note = QStringLiteral("вне области определения");
            result.rows.append(row);
            continue;
        }

        QString error;
        if (evaluateAt(expressions.at(segment), x, row.y, &error)) {
            row.defined = true;
            row.note = QStringLiteral("участок %1").arg(segment + 1);
            result.segments[segment].append(QPointF(x, row.y));
        } else if (isUndefinedError(error)) {
            row.kind = QStringLiteral("undefined");
            row.note = QStringLiteral("не определено");
        } else {
            result.error = QStringLiteral("Участок %1: %2").arg(segment + 1).arg(error);
            return {};
        }
        result.rows.append(row);
    }

    // Отдельные точки на границах: даже если они не попали в прогрессию,
    // видно поведение функции слева и справа от стыка.
    auto addBoundaryRow = [&result, &expressions](double x, int segment, const QString &note) {
        PiecewiseTableRow row;
        row.x = x;
        row.kind = QStringLiteral("boundary");
        row.note = note;

        QString error;
        if (PiecewiseAlgo::evaluateAt(expressions.at(segment), x, row.y, &error)) {
            row.defined = true;
            result.segments[segment].append(QPointF(x, row.y));
        } else if (isUndefinedError(error)) {
            row.note = note + QStringLiteral(" (не определено)");
        } else {
            result.error = QStringLiteral("Участок %1: %2").arg(segment + 1).arg(error);
            return false;
        }
        result.rows.append(row);
        return true;
    };

    if (!addBoundaryRow(ranges.first().left, 0, QStringLiteral("левая граница"))) {
        return {};
    }
    for (int i = 0; i < ranges.size(); ++i) {
        const QString rightNote = i == ranges.size() - 1
                                      ? QStringLiteral("правая граница")
                                      : QStringLiteral("левый предел на стыке");
        if (!addBoundaryRow(ranges[i].right, i, rightNote)) {
            return {};
        }
        if (i + 1 < ranges.size()
            && !addBoundaryRow(ranges[i + 1].left, i + 1, QStringLiteral("правый предел на стыке"))) {
            return {};
        }
    }

    // Точки из прогрессии и граничные точки могли дублироваться — убираем
    // дубликаты, сохраняя порядок по x.
    for (QVector<QPointF> &points : result.segments) {
        std::sort(points.begin(), points.end(), [](const QPointF &a, const QPointF &b) {
            return a.x() < b.x();
        });
        QVector<QPointF> unique;
        unique.reserve(points.size());
        for (const QPointF &point : points) {
            if (!unique.isEmpty() && std::abs(point.x() - unique.last().x()) < 1e-9) {
                unique.last() = point;
            } else {
                unique.append(point);
            }
        }
        points = unique;
    }
    return result;
}

QStringList PiecewiseAlgo::boundaryTexts(const QVector<PiecewiseRange> &ranges)
{
    QStringList result;
    for (const PiecewiseRange &range : ranges) {
        result.append(QString::number(range.left, 'g', 12));
        result.append(QString::number(range.right, 'g', 12));
    }
    return result;
}

QVariantList PiecewiseAlgo::testPoints()
{
    const QVector<double> xs = {
        -2.0 * kPi, -kPi, kPi, 2.0 * kPi,
        -5.0, -3.0 * kPi / 2.0, -4.0, -2.0, 0.0, 2.0, 4.0, 5.0, 3.0 * kPi / 2.0
    };

    QVariantList result;
    result.reserve(xs.size());
    for (double x : xs) {
        const double y = f(x);
        QVariantMap item;
        item.insert(QStringLiteral("x"), x);
        item.insert(QStringLiteral("y"), std::isfinite(y) ? y : QVariant());
        item.insert(QStringLiteral("yText"), std::isfinite(y) ? QString::number(y, 'g', 8) : QStringLiteral("не определено"));
        result.append(item);
    }
    return result;
}
