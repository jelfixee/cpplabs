#include "PiecewiseAlgo.h"

#include <QtMath>

#include <cmath>
#include <limits>

#include <QVariantMap>

#include "core/parser/ParserService.h"

namespace {
constexpr double kPi = 3.14159265358979323846;
}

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

    const double a1 = -2.0 * kPi;
    const double a2 = -kPi;
    const double b2 = kPi;
    const double b3 = 2.0 * kPi;

    const int perSegment = std::max(2, samples / 3);
    QVector<QVector<QPointF>> segments;
    segments.reserve(3);

    auto sampleRange = [perSegment](double from, double to, bool includeEnd) {
        QVector<QPointF> points;
        points.reserve(perSegment);
        const int count = perSegment;
        for (int i = 0; i < count; ++i) {
            const double t = count == 1 ? 0.0 : static_cast<double>(i) / static_cast<double>(count - 1);
            double x = from + (to - from) * t;
            if (!includeEnd && i == count - 1) {
                x = std::nextafter(to, from);
            }
            const double y = PiecewiseAlgo::f(x);
            if (std::isfinite(y)) {
                points.append(QPointF(x, y));
            }
        }
        return points;
    };

    segments.append(sampleRange(a1, a2, false));
    segments.append(sampleRange(a2, b2, false));
    segments.append(sampleRange(kPi, b3, true));
    return segments;
}

QStringList PiecewiseAlgo::defaultFunctions()
{
    return { QStringLiteral("pi*sin(x)"), QStringLiteral("pi-abs(x)"), QStringLiteral("pi*sin(x)^3") };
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

    static ParserService parser;
    const double ranges[3][2] = {
        { -2.0 * kPi, -kPi }, { -kPi, kPi }, { kPi, 2.0 * kPi }
    };

    QVector<QVector<QPointF>> segments;
    segments.reserve(3);
    const int perSegment = std::max(2, samples / 3);

    for (int segment = 0; segment < 3; ++segment) {
        QVector<QPointF> points;
        points.reserve(perSegment);
        const bool includeEnd = segment == 2;
        for (int i = 0; i < perSegment; ++i) {
            const double t = static_cast<double>(i) / static_cast<double>(perSegment - 1);
            double x = ranges[segment][0] + (ranges[segment][1] - ranges[segment][0]) * t;
            if (!includeEnd && i == perSegment - 1) {
                x = std::nextafter(x, ranges[segment][0]);
            }

            QVariantMap vars;
            vars.insert(QStringLiteral("x"), x);
            bool ok = false;
            QString parseError;
            const double y = parser.eval(functions.at(segment), vars, ok, parseError);
            if (!ok) {
                if (error) {
                    *error = QStringLiteral("Участок %1: %2").arg(segment + 1).arg(parseError);
                }
                return {};
            }
            points.append(QPointF(x, y));
        }
        segments.append(points);
    }
    return segments;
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
