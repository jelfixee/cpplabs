#pragma once

#include <QAbstractItemModel>
#include <QAbstractTableModel>
#include <QObject>
#include <QString>
#include <QVariantMap>
#include <QVector>
#include <QtQml/qqmlregistration.h>

#include <array>

#include "core/validation/ValidatorService.h"

using BreakdownRow = std::array<QString, 3>;

class FloatBreakdownModel : public QAbstractTableModel
{
public:
    explicit FloatBreakdownModel(QObject *parent = nullptr);

    int rowCount(const QModelIndex &parent = QModelIndex()) const override;
    int columnCount(const QModelIndex &parent = QModelIndex()) const override;
    QVariant data(const QModelIndex &index, int role = Qt::DisplayRole) const override;
    QVariant headerData(int section, Qt::Orientation orientation,
                        int role = Qt::DisplayRole) const override;

    void setRows(const QVector<BreakdownRow> &rows);

private:
    QVector<BreakdownRow> m_rows;
};

class Lab4Controller : public QObject
{
    Q_OBJECT
    QML_ELEMENT

public:
    explicit Lab4Controller(QObject *parent = nullptr);

    Q_PROPERTY(int result READ result NOTIFY resultChanged)
    Q_PROPERTY(QVariantMap radixValues READ radixValues NOTIFY resultChanged)
    Q_PROPERTY(QVariantMap radixConversion READ radixConversion NOTIFY radixConversionChanged)
    Q_PROPERTY(QVariantMap breakdown READ breakdown NOTIFY breakdownChanged)
    Q_PROPERTY(QAbstractItemModel *breakdownModel READ breakdownModel CONSTANT)
    Q_PROPERTY(bool asciiResult READ asciiResult NOTIFY asciiResultChanged)
    Q_PROPERTY(QString bitsString READ bitsString NOTIFY bitsStringChanged)
    Q_PROPERTY(QString floatError READ floatError NOTIFY floatErrorChanged)
    Q_PROPERTY(QString asciiError READ asciiError NOTIFY asciiErrorChanged)
    Q_PROPERTY(QString asciiCode READ asciiCode NOTIFY asciiCodeChanged)

    int result() const;
    QVariantMap radixValues() const;
    QVariantMap radixConversion() const;
    QVariantMap breakdown() const;
    QAbstractItemModel *breakdownModel();
    bool asciiResult() const;
    QString bitsString() const;
    QString floatError() const;
    QString asciiError() const;
    QString asciiCode() const;

    Q_INVOKABLE QString validateFloat(QString input) const;
    Q_INVOKABLE QString validateAscii(QString input) const;
    Q_INVOKABLE QString validateRadixNumber(QString input) const;

    Q_INVOKABLE void computeHexWidth();
    Q_INVOKABLE void convertRadix(QString input, int base);
    Q_INVOKABLE void analyzeFloat(QString input);
    Q_INVOKABLE void analyzeAscii(QString input);

signals:
    void resultChanged();
    void radixConversionChanged();
    void breakdownChanged();
    void asciiResultChanged();
    void bitsStringChanged();
    void floatErrorChanged();
    void asciiErrorChanged();
    void asciiCodeChanged();

private:
    void setResult(int value);
    void setRadixConversion(const QVariantMap &value);
    void setBreakdown(const QVariantMap &value);
    void setAsciiResult(bool value);
    void setBitsString(const QString &value);
    void setFloatError(const QString &value);
    void setAsciiError(const QString &value);
    void setAsciiCode(const QString &value);

    int m_result = 0;
    QVariantMap m_radixValues;
    QVariantMap m_radixConversion;
    QVariantMap m_breakdown;
    FloatBreakdownModel m_breakdownModel;
    bool m_asciiResult = false;
    QString m_bitsString;
    QString m_floatError;
    QString m_asciiError;
    QString m_asciiCode;
    ValidatorService m_validator;
};
