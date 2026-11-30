#pragma once

#include <QFutureWatcher>
#include <QObject>
#include <QString>
#include <QVariantList>
#include <QtQml/qqmlregistration.h>

#include "core/labs/lab2/Lab2Algo.h"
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
    Q_PROPERTY(QVariantList regionPoints READ regionPoints NOTIFY regionPointsChanged)
    // Замыкающий контур области в координатах графика: верхняя и нижняя границы
    // для каждого x. Один полигон вместо thousand точечных маркеров.
    Q_PROPERTY(QVariantList regionContour READ regionContour NOTIFY regionContourChanged)
    Q_PROPERTY(QString regionExpression READ regionExpression WRITE setRegionExpression
               NOTIFY regionExpressionChanged)
    Q_PROPERTY(QString resultText READ resultText NOTIFY resultTextChanged)

    double pointX() const;
    double pointY() const;
    bool inside() const;
    QVariantList regionPoints() const;
    QVariantList regionContour() const;
    QString regionExpression() const;
    QString resultText() const;

    void setPointX(double value);
    void setPointY(double value);
    void setRegionExpression(const QString &value);

    Q_INVOKABLE void check();
    Q_INVOKABLE QString validateCoordinate(const QString &value) const;
    Q_INVOKABLE QString validateRegionExpression(const QString &value) const;
    Q_INVOKABLE QVariantMap evaluateRegionExpression(double x, double y) const;
    Q_INVOKABLE QString sourceCode() const;

signals:
    void pointXChanged();
    void pointYChanged();
    void insideChanged();
    void regionPointsChanged();
    void regionContourChanged();
    void regionExpressionChanged();
    void resultTextChanged();

private:
    static QVariantList buildRegionPoints();
    void scheduleContourRebuild();
    void onContourReady();
    void setInside(bool value);
    void setRegionContour(const QVariantList &points);
    void setResultText(const QString &text);

    double m_pointX = 0.5;
    double m_pointY = 0.5;
    bool m_inside = false;
    QVariantList m_regionPoints;
    QVariantList m_regionContour;
    QString m_regionExpression = Lab2Algo::defaultExpression();
    QString m_contourExpression;
    QString m_computingExpression;
    bool m_contourRunning = false;
    QString m_resultText;
    ValidatorService m_validator;
    QFutureWatcher<QVariantList> m_contourWatcher;
};
