#pragma once

#include <QObject>
#include <QPointF>
#include <QString>
#include <QtQml/qqmlregistration.h>
#include <QVariantList>
#include <QVector>

#include "core/validation/ValidatorService.h"

class Lab1Controller : public QObject
{
    Q_OBJECT
    QML_ELEMENT

public:
    explicit Lab1Controller(QObject *parent = nullptr);

    Q_PROPERTY(QString expr1 READ expr1 WRITE setExpr1 NOTIFY expr1Changed)
    Q_PROPERTY(QString expr2 READ expr2 WRITE setExpr2 NOTIFY expr2Changed)
    Q_PROPERTY(QString arg READ arg WRITE setArg NOTIFY argChanged)
    Q_PROPERTY(bool degrees READ degrees WRITE setDegrees NOTIFY degreesChanged)
    Q_PROPERTY(QVariantList points1 READ points1 NOTIFY points1Changed)
    Q_PROPERTY(QVariantList points2 READ points2 NOTIFY points2Changed)
    Q_PROPERTY(double markerX READ markerX NOTIFY markersChanged)
    Q_PROPERTY(double markerY1 READ markerY1 NOTIFY markersChanged)
    Q_PROPERTY(double markerY2 READ markerY2 NOTIFY markersChanged)
    Q_PROPERTY(QString resultText READ resultText NOTIFY resultTextChanged)

    QString expr1() const;
    QString expr2() const;
    QString arg() const;
    bool degrees() const;
    QVariantList points1() const;
    QVariantList points2() const;
    double markerX() const;
    double markerY1() const;
    double markerY2() const;
    QString resultText() const;

    void setExpr1(const QString &value);
    void setExpr2(const QString &value);
    void setArg(const QString &value);
    void setDegrees(bool value);

    Q_INVOKABLE void compute();
    Q_INVOKABLE QString validate();
    Q_INVOKABLE QString validateExpr1() const;
    Q_INVOKABLE QString validateExpr2() const;
    Q_INVOKABLE QString validateArg() const;

signals:
    void expr1Changed();
    void expr2Changed();
    void argChanged();
    void degreesChanged();
    void points1Changed();
    void points2Changed();
    void markersChanged();
    void resultTextChanged();

private:
    double argumentValue(bool *ok = nullptr) const;
    static QVariantList toVariantList(const QVector<QPointF> &points);
    void setPoints1(const QVariantList &points);
    void setPoints2(const QVariantList &points);
    void setMarkers(double x, double y1, double y2);
    void setResultText(const QString &text);

    QString m_expr1;
    QString m_expr2;
    QString m_arg;
    bool m_degrees = true;
    QVariantList m_points1;
    QVariantList m_points2;
    double m_markerX = 0.0;
    double m_markerY1 = 0.0;
    double m_markerY2 = 0.0;
    QString m_resultText;
    ValidatorService m_validator;
};
