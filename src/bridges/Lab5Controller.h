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

class DoubleBreakdownModel : public QAbstractTableModel
{
public:
    using BreakdownRow = std::array<QString, 3>;

    explicit DoubleBreakdownModel(QObject *parent = nullptr);

    int rowCount(const QModelIndex &parent = QModelIndex()) const override;
    int columnCount(const QModelIndex &parent = QModelIndex()) const override;
    QVariant data(const QModelIndex &index, int role = Qt::DisplayRole) const override;
    QVariant headerData(int section, Qt::Orientation orientation,
                        int role = Qt::DisplayRole) const override;

    void setRows(const QVector<BreakdownRow> &rows);

private:
    QVector<BreakdownRow> m_rows;
};

class Lab5Controller : public QObject
{
    Q_OBJECT
    QML_ELEMENT

public:
    explicit Lab5Controller(QObject *parent = nullptr);

    Q_PROPERTY(QVariantMap breakdown READ breakdown NOTIFY breakdownChanged)
    Q_PROPERTY(QAbstractItemModel *breakdownModel READ breakdownModel CONSTANT)
    Q_PROPERTY(QString bitsString READ bitsString NOTIFY bitsStringChanged)
    Q_PROPERTY(double decimalValue READ decimalValue NOTIFY decimalValueChanged)
    Q_PROPERTY(QString errorText READ errorText NOTIFY errorTextChanged)

    QVariantMap breakdown() const;
    QAbstractItemModel *breakdownModel();
    QString bitsString() const;
    double decimalValue() const;
    QString errorText() const;

    Q_INVOKABLE QString validateDecimal(QString input) const;
    Q_INVOKABLE QString validateParts(QString sign, QString intPart, QString fractPart) const;
    Q_INVOKABLE void build(QString sign, QString intPart, QString fractPartString);
    Q_INVOKABLE void parse(QString decimalString);

signals:
    void breakdownChanged();
    void bitsStringChanged();
    void decimalValueChanged();
    void errorTextChanged();

private:
    void applyBits(std::uint64_t bits, const QString &sourceValue);
    void setBreakdown(const QVariantMap &value);
    void setBitsString(const QString &value);
    void setDecimalValue(double value);
    void setErrorText(const QString &value);

    QVariantMap m_breakdown;
    DoubleBreakdownModel m_breakdownModel;
    QString m_bitsString;
    double m_decimalValue = 0.0;
    QString m_errorText;
    ValidatorService m_validator;
};
