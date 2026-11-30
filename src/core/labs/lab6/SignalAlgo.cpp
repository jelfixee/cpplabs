#include "SignalAlgo.h"

#include <QVariantList>
#include <QVariantMap>

#include <algorithm>
#include <cmath>
#include <limits>

#include "core/parser/ParserService.h"

namespace {

constexpr double kPi = 3.14159265358979323846;
constexpr int kPlotSamples = 400;

double sinc(double x)
{
    if (std::fabs(x) < 1e-12) {
        return 1.0;
    }
    return std::sin(kPi * x) / (kPi * x);
}

double evalExpr(ParserService &parser, const QString &expr, double t, bool &ok)
{
    QVariantMap vars;
    vars.insert(QStringLiteral("t"), t);
    vars.insert(QStringLiteral("x"), t);
    QString error;
    const double value = parser.eval(expr, vars, ok, error);
    if (!ok || !std::isfinite(value)) {
        ok = false;
        return 0.0;
    }
    ok = true;
    return value;
}

double quantize(double value, double step)
{
    if (step <= 0.0) {
        return value;
    }
    return std::round(value / step) * step;
}

QVariantMap pointMap(double x, double y)
{
    QVariantMap p;
    p.insert(QStringLiteral("x"), x);
    p.insert(QStringLiteral("y"), y);
    return p;
}

} // namespace

double SignalAlgo::reconstructKotelnikov(const QVector<double> &sampleTimes,
                                         const QVector<double> &sampleValues,
                                         double t, double samplePeriod)
{
    if (sampleTimes.isEmpty() || sampleTimes.size() != sampleValues.size() || samplePeriod <= 0.0) {
        return std::numeric_limits<double>::quiet_NaN();
    }

    double sum = 0.0;
    for (int i = 0; i < sampleTimes.size(); ++i) {
        const double arg = (t - sampleTimes[i]) / samplePeriod;
        sum += sampleValues[i] * sinc(arg);
    }
    return sum;
}

QVector<double> SignalAlgo::reconstructSplines(const QVector<double> &sampleTimes,
                                               const QVector<double> &sampleValues,
                                               const QVector<double> &reconstructionTimes)
{
    QVector<double> result;
    const int n = sampleTimes.size();
    if (n < 2 || sampleValues.size() != n || reconstructionTimes.isEmpty()) {
        result.fill(std::numeric_limits<double>::quiet_NaN(), reconstructionTimes.size());
        return result;
    }

    // Natural cubic spline: build tridiagonal system for second derivatives.
    QVector<double> h(n - 1);
    for (int i = 0; i < n - 1; ++i) {
        h[i] = sampleTimes[i + 1] - sampleTimes[i];
        if (h[i] <= 0.0) {
            result.fill(std::numeric_limits<double>::quiet_NaN(), reconstructionTimes.size());
            return result;
        }
    }

    QVector<double> alpha(n, 0.0);
    for (int i = 1; i < n - 1; ++i) {
        alpha[i] = (3.0 / h[i]) * (sampleValues[i + 1] - sampleValues[i])
                   - (3.0 / h[i - 1]) * (sampleValues[i] - sampleValues[i - 1]);
    }

    QVector<double> l(n, 1.0);
    QVector<double> mu(n, 0.0);
    QVector<double> z(n, 0.0);
    for (int i = 1; i < n - 1; ++i) {
        l[i] = 2.0 * (sampleTimes[i + 1] - sampleTimes[i - 1]) - h[i - 1] * mu[i - 1];
        if (std::fabs(l[i]) < 1e-15) {
            result.fill(std::numeric_limits<double>::quiet_NaN(), reconstructionTimes.size());
            return result;
        }
        mu[i] = h[i] / l[i];
        z[i] = (alpha[i] - h[i - 1] * z[i - 1]) / l[i];
    }

    QVector<double> c(n, 0.0);
    QVector<double> bCoef(n - 1, 0.0);
    QVector<double> dCoef(n - 1, 0.0);
    for (int j = n - 2; j >= 0; --j) {
        c[j] = z[j] - mu[j] * c[j + 1];
        bCoef[j] = (sampleValues[j + 1] - sampleValues[j]) / h[j]
                   - h[j] * (c[j + 1] + 2.0 * c[j]) / 3.0;
        dCoef[j] = (c[j + 1] - c[j]) / (3.0 * h[j]);
    }

    result.reserve(reconstructionTimes.size());
    for (double x : reconstructionTimes) {
        int seg = n - 2;
        if (x <= sampleTimes.front()) {
            seg = 0;
        } else if (x >= sampleTimes.back()) {
            seg = n - 2;
        } else {
            auto it = std::upper_bound(sampleTimes.begin(), sampleTimes.end(), x);
            seg = static_cast<int>(it - sampleTimes.begin()) - 1;
            seg = std::clamp(seg, 0, n - 2);
        }
        const double dx = x - sampleTimes[seg];
        const double y = sampleValues[seg] + bCoef[seg] * dx + c[seg] * dx * dx + dCoef[seg] * dx * dx * dx;
        result.append(y);
    }
    return result;
}

QVariantMap SignalAlgo::analyze(QString funcExpr, double a, double b, double freq,
                                double stepQuant, QString method)
{
    QVariantMap out;
    out.insert(QStringLiteral("ok"), false);

    if (funcExpr.trimmed().isEmpty()) {
        out.insert(QStringLiteral("error"), QStringLiteral("Функция не задана"));
        return out;
    }
    if (!std::isfinite(a) || !std::isfinite(b) || !(b > a)) {
        out.insert(QStringLiteral("error"), QStringLiteral("Интервал должен быть конечным и b > a"));
        return out;
    }
    if (!std::isfinite(freq) || freq <= 0.0) {
        out.insert(QStringLiteral("error"), QStringLiteral("Частота дискретизации должна быть > 0"));
        return out;
    }
    if (!std::isfinite(stepQuant) || stepQuant <= 0.0) {
        out.insert(QStringLiteral("error"), QStringLiteral("Шаг квантования должен быть > 0"));
        return out;
    }

    const QString m = method.trimmed().toLower();
    const bool useKotelnikov = m.isEmpty() || m.contains(QStringLiteral("kotel")) || m.contains(QStringLiteral("котел"));
    const bool useSplines = m.contains(QStringLiteral("spline")) || m.contains(QStringLiteral("сплайн"));
    if (!useKotelnikov && !useSplines) {
        out.insert(QStringLiteral("error"), QStringLiteral("Неизвестный метод восстановления"));
        return out;
    }

    ParserService parser;
    bool ok = false;
    evalExpr(parser, funcExpr, a, ok);
    if (!ok) {
        out.insert(QStringLiteral("error"), QStringLiteral("Не удалось вычислить функцию в точке a"));
        return out;
    }

    const double samplePeriod = 1.0 / freq;
    QVector<double> sampleTimes;
    QVector<double> sampleValues;
    for (double t = a; t <= b + samplePeriod * 0.5; t += samplePeriod) {
        const double tt = std::min(t, b);
        bool vok = false;
        const double v = evalExpr(parser, funcExpr, tt, vok);
        if (!vok) {
            out.insert(QStringLiteral("error"), QStringLiteral("Ошибка вычисления функции при дискретизации"));
            return out;
        }
        sampleTimes.append(tt);
        sampleValues.append(quantize(v, stepQuant));
        if (tt >= b) break;
    }

    if (sampleTimes.size() < 2) {
        out.insert(QStringLiteral("error"), QStringLiteral("Недостаточно отсчётов для восстановления"));
        return out;
    }

    QVector<double> plotTimes;
    plotTimes.reserve(kPlotSamples);
    for (int i = 0; i < kPlotSamples; ++i) {
        const double t = a + (b - a) * i / static_cast<double>(kPlotSamples - 1);
        plotTimes.append(t);
    }

    QVector<double> originalValues;
    originalValues.reserve(plotTimes.size());
    for (double t : plotTimes) {
        bool vok = false;
        const double v = evalExpr(parser, funcExpr, t, vok);
        if (!vok) {
            out.insert(QStringLiteral("error"), QStringLiteral("Ошибка вычисления исходной функции"));
            return out;
        }
        originalValues.append(v);
    }

    QVector<double> reconstructedValues;
    reconstructedValues.reserve(plotTimes.size());
    if (useSplines) {
        reconstructedValues = SignalAlgo::reconstructSplines(sampleTimes, sampleValues, plotTimes);
    } else {
        for (double t : plotTimes) {
            reconstructedValues.append(reconstructKotelnikov(sampleTimes, sampleValues, t, samplePeriod));
        }
    }

    QVariantList originalSeries;
    QVariantList sampledSeries;
    QVariantList reconstructedSeries;
    QVariantList table;
    originalSeries.reserve(plotTimes.size());
    reconstructedSeries.reserve(plotTimes.size());

    double mse = 0.0;
    double maxDelta = 0.0;
    int validCount = 0;
    for (int i = 0; i < plotTimes.size(); ++i) {
        const double t = plotTimes[i];
        const double orig = originalValues[i];
        const double rec = reconstructedValues[i];
        originalSeries.append(pointMap(t, orig));
        if (std::isfinite(rec)) {
            reconstructedSeries.append(pointMap(t, rec));
            const double delta = std::fabs(orig - rec);
            mse += delta * delta;
            maxDelta = std::max(maxDelta, delta);
            ++validCount;
        }
    }

    if (validCount > 0) {
        mse /= static_cast<double>(validCount);
    }

    for (int i = 0; i < sampleTimes.size(); ++i) {
        sampledSeries.append(pointMap(sampleTimes[i], sampleValues[i]));
        QVariantMap row;
        row.insert(QStringLiteral("index"), i);
        row.insert(QStringLiteral("t"), sampleTimes[i]);
        bool vok = false;
        const double origAtSample = evalExpr(parser, funcExpr, sampleTimes[i], vok);
        row.insert(QStringLiteral("original"), vok ? origAtSample : std::numeric_limits<double>::quiet_NaN());
        row.insert(QStringLiteral("quantized"), sampleValues[i]);
        row.insert(QStringLiteral("delta"), vok ? std::fabs(origAtSample - sampleValues[i]) : std::numeric_limits<double>::quiet_NaN());
        table.append(row);
    }

    double minY = originalValues.first();
    double maxY = originalValues.first();
    for (double v : originalValues) { minY = std::min(minY, v); maxY = std::max(maxY, v); }
    for (double v : sampleValues) { minY = std::min(minY, v); maxY = std::max(maxY, v); }
    for (double v : reconstructedValues) { if (std::isfinite(v)) { minY = std::min(minY, v); maxY = std::max(maxY, v); } }

    const double levelStart = std::floor(minY / stepQuant) * stepQuant;
    const double levelEnd = std::ceil(maxY / stepQuant) * stepQuant;
    QVariantList quantLevels;
    int levelCount = 0;
    for (double level = levelStart; level <= levelEnd + stepQuant * 0.5 && levelCount < 200; level += stepQuant, ++levelCount) {
        QVariantList line;
        QVariantMap p1; p1.insert(QStringLiteral("x"), a); p1.insert(QStringLiteral("y"), level);
        QVariantMap p2; p2.insert(QStringLiteral("x"), b); p2.insert(QStringLiteral("y"), level);
        line.append(p1);
        line.append(p2);
        quantLevels.append(line);
    }

    out.insert(QStringLiteral("ok"), true);
    out.insert(QStringLiteral("error"), QString());
    out.insert(QStringLiteral("original"), originalSeries);
    out.insert(QStringLiteral("sampled"), sampledSeries);
    out.insert(QStringLiteral("reconstructed"), reconstructedSeries);
    out.insert(QStringLiteral("quantLevels"), quantLevels);
    out.insert(QStringLiteral("table"), table);
    out.insert(QStringLiteral("mse"), mse);
    out.insert(QStringLiteral("maxDelta"), maxDelta);
    out.insert(QStringLiteral("theorMaxDelta"), stepQuant / 2.0);
    out.insert(QStringLiteral("sampleCount"), sampleTimes.size());
    return out;
}
