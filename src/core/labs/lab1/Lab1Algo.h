#pragma once

#include <QPointF>
#include <QString>
#include <QVector>

class Lab1Algo
{
public:
    static double evalFunction(QString expr, double arg, bool degrees);
    static bool compareValues(double a, double b, double eps = 1e-10);
    static QVector<QPointF> sampleFunction(QString expr, double from, double to, int samples, bool degrees);
};
