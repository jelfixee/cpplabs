#pragma once

#include <QPointF>
#include <QString>
#include <QStringList>
#include <QVariantList>
#include <QVector>

class PiecewiseAlgo
{
public:
    static double f(double x);
    static QVector<QVector<QPointF>> sampleSegments(int samples = 100);
    static QVariantList testPoints();

    static QStringList defaultFunctions();
    static QVector<QVector<QPointF>> sampleSegmentsWithFunctions(const QStringList &expressions,
                                                                 int samples,
                                                                 QString *error = nullptr);
};
