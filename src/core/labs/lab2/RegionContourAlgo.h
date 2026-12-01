#pragma once

#include <QPointF>
#include <QString>
#include <QVector>

// Снимок параметров сканирования области. Уходит в рабочий поток целиком,
// чтобы результат можно было сравнить с актуальным запросом и отбросить
// устаревший расчёт.
struct RegionScanRequest
{
    QString expression;
    double xMin = -5.0;
    double xMax = 5.0;
    double yMin = -5.0;
    double yMax = 5.0;
    // Число экранных строк/столбцов сканирования (шаг ~2–4 пикселя).
    int rows = 100;
    int columns = 100;

    bool operator==(const RegionScanRequest &other) const
    {
        return expression == other.expression
            && xMin == other.xMin && xMax == other.xMax
            && yMin == other.yMin && yMax == other.yMax
            && rows == other.rows && columns == other.columns;
    }

    bool operator!=(const RegionScanRequest &other) const
    {
        return !(*this == other);
    }
};

// Одна связная полоса области: верхняя и нижняя границы в координатах графика.
// В scanline-алгоритме «верхняя» — правый край интервала, «нижняя» — левый.
struct RegionBand
{
    QVector<QPointF> upper;
    QVector<QPointF> lower;
};

struct RegionScanResult
{
    QVector<RegionBand> bands;
    // Для строгих неравенств (<, >) граница рисуется пунктиром, как в Desmos.
    bool dashedBorder = false;
};

class RegionContourAlgo
{
public:
    // Сканирует видимую область по строкам. Для каждой строки ищутся интервалы
    // x, где выражение истинно; границы каждого интервала уточняются бисекцией.
    static RegionScanResult scan(const RegionScanRequest &request);
    static bool hasStrictBoundary(const QString &expression);
};
