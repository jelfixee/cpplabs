#include "Lab1Algo.h"

#include <cmath>
#include <limits>

#include <QVariantMap>

#include "core/parser/ParserService.h"

namespace {
constexpr double kPi = 3.14159265358979323846;
constexpr double kDegreesToRadians = kPi / 180.0;

// ParserService owns the muParser instance; lab code never depends on muParser directly.
ParserService &sharedParser()
{
    static ParserService parser;
    return parser;
}
}

double Lab1Algo::evalFunction(QString expr, double arg, bool degrees)
{
    const double x = degrees ? arg * kDegreesToRadians : arg;

    QVariantMap vars;
    vars.insert(QStringLiteral("x"), x);

    bool ok = false;
    QString error;
    const double value = sharedParser().eval(expr, vars, ok, error);
    if (!ok || !std::isfinite(value)) {
        return std::numeric_limits<double>::quiet_NaN();
    }
    return value;
}

bool Lab1Algo::compareValues(double a, double b, double eps)
{
    if (std::isnan(a) || std::isnan(b)) {
        return false;
    }
    return std::fabs(a - b) <= std::fabs(eps);
}

QVector<QPointF> Lab1Algo::sampleFunction(QString expr, double from, double to, int samples, bool degrees)
{
    QVector<QPointF> points;
    if (samples < 2 || std::isnan(from) || std::isnan(to)) {
        return points;
    }

    points.reserve(samples);
    const double step = (to - from) / static_cast<double>(samples - 1);
    for (int i = 0; i < samples; ++i) {
        const double x = (i == samples - 1) ? to : (from + step * static_cast<double>(i));
        const double y = evalFunction(expr, x, degrees);
        if (std::isfinite(y)) {
            points.append(QPointF(x, y));
        }
    }
    return points;
}
