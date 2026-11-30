#pragma once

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

    Q_PROPERTY(double pointX READ pointX WRITE setPointX NOTIFY pointXChanged)
    Q_PROPERTY(double pointY READ pointY WRITE setPointY NOTIFY pointYChanged)
    Q_PROPERTY(bool inside READ inside NOTIFY insideChanged)
    Q_PROPERTY(QVariantList regionPoints READ regionPoints NOTIFY regionPointsChanged)
    Q_PROPERTY(QVariantList regionGridPoints READ regionGridPoints NOTIFY regionGridPointsChanged)
    Q_PROPERTY(QString regionExpression READ regionExpression WRITE setRegionExpression
               NOTIFY regionExpressionChanged)
    Q_PROPERTY(QString resultText READ resultText NOTIFY resultTextChanged)

    double pointX() const;
    double pointY() const;
    bool inside() const;
    QVariantList regionPoints() const;
    QVariantList regionGridPoints() const;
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
    void regionGridPointsChanged();
    void regionExpressionChanged();
    void resultTextChanged();

private:
    static QVariantList buildRegionPoints();
    void rebuildRegionGrid();
    void setInside(bool value);
    void setRegionGridPoints(const QVariantList &points);
    void setResultText(const QString &text);

    double m_pointX = 0.5;
    double m_pointY = 0.5;
    bool m_inside = false;
    QVariantList m_regionPoints;
    QVariantList m_regionGridPoints;
    QString m_regionExpression = Lab2Algo::defaultExpression();
    QString m_resultText;
    ValidatorService m_validator;
};
