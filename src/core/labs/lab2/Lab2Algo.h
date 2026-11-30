#pragma once

#include <QString>

class Lab2Algo
{
public:
    // Область: единичный квадрат [0, 1] x [0, 1]
    // объединённый с четвертью единичного круга (x >= 0, y <= 0, x^2 + y^2 <= 1).
    static bool isInside(double x, double y);

    static QString defaultExpression();
    static bool evaluateExpression(const QString &expression, double x, double y,
                                   bool &inside, QString &error);
};
