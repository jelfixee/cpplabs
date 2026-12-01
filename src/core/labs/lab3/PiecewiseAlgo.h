#pragma once

#include <QPointF>
#include <QString>
#include <QStringList>
#include <QVariantList>
#include <QVector>

struct PiecewiseRange
{
    double left = 0.0;
    double right = 0.0;
};

// Строка таблицы значений. kind: "normal", "undefined" или "boundary".
struct PiecewiseTableRow
{
    double x = 0.0;
    double y = 0.0;
    bool defined = false;
    QString kind;
    QString note;
};

struct PiecewiseEvaluation
{
    QVector<QVector<QPointF>> segments;
    QVector<PiecewiseTableRow> rows;
    QString error;
};

class PiecewiseAlgo
{
public:
    static double f(double x);
    static QVector<QVector<QPointF>> sampleSegments(int samples = 100);
    static QVariantList testPoints();

    static QStringList defaultFunctions();
    static QVector<PiecewiseRange> defaultRanges();
    static QVector<QVector<QPointF>> sampleSegmentsWithFunctions(const QStringList &expressions,
                                                                  int samples,
                                                                  QString *error = nullptr);

    // Полный расчёт: график по трём участкам и таблица значений на всей
    // области определения плюс отдельные граничные точки.
    static PiecewiseEvaluation evaluate(const QStringList &expressions,
                                        const QVector<PiecewiseRange> &ranges,
                                        int samples);
    static bool evaluateAt(const QString &expression, double x, double &y,
                           QString *error = nullptr);
    static QStringList boundaryTexts(const QVector<PiecewiseRange> &ranges);
};
