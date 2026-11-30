#pragma once

#include <QPointF>
#include <QString>
#include <QVariantList>
#include <QVector>

class PiecewiseAlgo
{
public:
    static double f(double x);
    static QVector<QVector<QPointF>> sampleSegments(int samples = 100);
    static QVariantList testPoints();
};
