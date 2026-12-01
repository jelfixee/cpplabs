#pragma once

#include <QFutureWatcher>
#include <QObject>
#include <QString>
#include <QVariantList>
#include <QtQml/qqmlregistration.h>

#include "core/labs/lab2/Lab2Algo.h"
#include "core/labs/lab2/RegionContourAlgo.h"
#include "core/validation/ValidatorService.h"

class Lab2Controller : public QObject
{
    Q_OBJECT
    QML_ELEMENT

public:
    explicit Lab2Controller(QObject *parent = nullptr);
    ~Lab2Controller() override;

    Q_PROPERTY(double pointX READ pointX WRITE setPointX NOTIFY pointXChanged)
    Q_PROPERTY(double pointY READ pointY WRITE setPointY NOTIFY pointYChanged)
    Q_PROPERTY(bool inside READ inside NOTIFY insideChanged)
    // Замкнутые полосы области в координатах графика: каждая содержит правую
    // (upper) и левую (lower) границы для набора строк сканирования.
    Q_PROPERTY(QVariantList regionContour READ regionContour NOTIFY regionContourChanged)
    Q_PROPERTY(bool regionDashedBorder READ regionDashedBorder NOTIFY regionContourChanged)
    Q_PROPERTY(QString regionExpression READ regionExpression WRITE setRegionExpression
               NOTIFY regionExpressionChanged)
    Q_PROPERTY(double regionXMin READ regionXMin WRITE setRegionXMin NOTIFY regionRangeChanged)
    Q_PROPERTY(double regionXMax READ regionXMax WRITE setRegionXMax NOTIFY regionRangeChanged)
    Q_PROPERTY(double regionYMin READ regionYMin WRITE setRegionYMin NOTIFY regionRangeChanged)
    Q_PROPERTY(double regionYMax READ regionYMax WRITE setRegionYMax NOTIFY regionRangeChanged)
    // Число строк/столбцов сканирования задаётся QML из размера Canvas (шаг 2–4 px).
    Q_PROPERTY(int regionScanRows READ regionScanRows WRITE setRegionScanRows
               NOTIFY regionScanChanged)
    Q_PROPERTY(int regionScanColumns READ regionScanColumns WRITE setRegionScanColumns
               NOTIFY regionScanChanged)
    Q_PROPERTY(QString resultText READ resultText NOTIFY resultTextChanged)

    double pointX() const;
    double pointY() const;
    bool inside() const;
    QVariantList regionContour() const;
    bool regionDashedBorder() const;
    QString regionExpression() const;
    double regionXMin() const;
    double regionXMax() const;
    double regionYMin() const;
    double regionYMax() const;
    int regionScanRows() const;
    int regionScanColumns() const;
    QString resultText() const;

    void setPointX(double value);
    void setPointY(double value);
    void setRegionExpression(const QString &value);
    void setRegionXMin(double value);
    void setRegionXMax(double value);
    void setRegionYMin(double value);
    void setRegionYMax(double value);
    void setRegionScanRows(int value);
    void setRegionScanColumns(int value);

    Q_INVOKABLE void check();
    Q_INVOKABLE QString validateCoordinate(const QString &value) const;
    Q_INVOKABLE QString validateRegionExpression(const QString &value) const;
    Q_INVOKABLE QVariantMap evaluateRegionExpression(double x, double y) const;
    Q_INVOKABLE QString sourceCode() const;

signals:
    void pointXChanged();
    void pointYChanged();
    void insideChanged();
    void regionContourChanged();
    void regionExpressionChanged();
    void regionRangeChanged();
    void regionScanChanged();
    void resultTextChanged();

private:
    void scheduleContourRebuild();
    void startContourComputation();
    void onContourReady();
    RegionScanRequest currentRequest() const;
    void setInside(bool value);
    void setRegionContour(const QVariantList &bands, bool dashedBorder);
    void setResultText(const QString &text);

    double m_pointX = 0.5;
    double m_pointY = 0.5;
    bool m_inside = false;
    QVariantList m_regionContour;
    bool m_regionDashedBorder = false;
    QString m_regionExpression = Lab2Algo::defaultExpression();
    double m_xMin = -5.0;
    double m_xMax = 5.0;
    double m_yMin = -5.0;
    double m_yMax = 5.0;
    int m_scanRows = 100;
    int m_scanColumns = 100;
    RegionScanRequest m_requested;
    RegionScanRequest m_computing;
    bool m_contourRunning = false;
    QString m_resultText;
    ValidatorService m_validator;
    QFutureWatcher<RegionScanResult> m_contourWatcher;
};
