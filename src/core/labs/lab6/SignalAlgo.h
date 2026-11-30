#pragma once

#include <QString>
#include <QVariantMap>
#include <QVector>

class SignalAlgo
{
public:
    // Reconstruct signal value at time t using Whittaker–Shannon (Kotelnikov) interpolation.
    // sampleTimes/sampleValues are sampled signal points, samplePeriod is Ts = 1/freq.
    static double reconstructKotelnikov(const QVector<double> &sampleTimes,
                                        const QVector<double> &sampleValues,
                                        double t, double samplePeriod);

    // Reconstruct signal on a uniform grid using natural cubic splines through samples.
    // Returns y values for each point in reconstructionTimes.
    static QVector<double> reconstructSplines(const QVector<double> &sampleTimes,
                                             const QVector<double> &sampleValues,
                                             const QVector<double> &reconstructionTimes);

    // Analyze signal: sample, quantize, reconstruct, compute errors.
    // Returns QVariantMap with keys: ok, error, original, sampled, reconstructed,
    // quantLevels, table, mse, maxDelta, theorMaxDelta.
    static QVariantMap analyze(QString funcExpr, double a, double b, double freq,
                               double stepQuant, QString method);
};
