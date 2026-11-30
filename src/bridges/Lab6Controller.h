#pragma once

#include <QAbstractTableModel>
#include <QObject>
#include <QString>
#include <QVariantList>
#include <QVector>
#include <QFutureWatcher>
#include <QtQml/qqmlregistration.h>

class Lab6TableModel : public QAbstractTableModel
{
    Q_OBJECT

public:
    explicit Lab6TableModel(QObject *parent = nullptr);

    int rowCount(const QModelIndex &parent = QModelIndex()) const override;
    int columnCount(const QModelIndex &parent = QModelIndex()) const override;
    QVariant data(const QModelIndex &index, int role = Qt::DisplayRole) const override;
    QVariant headerData(int section, Qt::Orientation orientation,
                        int role = Qt::DisplayRole) const override;

    void setRows(const QVariantList &rows);

private:
    QVariantList m_rows;
};

class Lab6Controller : public QObject
{
    Q_OBJECT
    QML_ELEMENT

public:
    explicit Lab6Controller(QObject *parent = nullptr);

    Q_PROPERTY(bool busy READ busy NOTIFY busyChanged)
    Q_PROPERTY(QString funcExpr READ funcExpr WRITE setFuncExpr NOTIFY funcExprChanged)
    Q_PROPERTY(double a READ a WRITE setA NOTIFY aChanged)
    Q_PROPERTY(double b READ b WRITE setB NOTIFY bChanged)
    Q_PROPERTY(double freq READ freq WRITE setFreq NOTIFY freqChanged)
    Q_PROPERTY(double stepQuant READ stepQuant WRITE setStepQuant NOTIFY stepQuantChanged)
    Q_PROPERTY(QString method READ method WRITE setMethod NOTIFY methodChanged)
    Q_PROPERTY(QVariantList seriesX READ seriesX NOTIFY seriesXChanged)
    Q_PROPERTY(QVariantList seriesXd READ seriesXd NOTIFY seriesXdChanged)
    Q_PROPERTY(QVariantList seriesXrec READ seriesXrec NOTIFY seriesXrecChanged)
    Q_PROPERTY(QVariantList quantLevels READ quantLevels NOTIFY quantLevelsChanged)
    Q_PROPERTY(QVariantList tableData READ tableData NOTIFY tableDataChanged)
    Q_PROPERTY(QAbstractItemModel *tableModel READ tableModel CONSTANT)
    Q_PROPERTY(double mse READ mse NOTIFY mseChanged)
    Q_PROPERTY(double maxDelta READ maxDelta NOTIFY maxDeltaChanged)
    Q_PROPERTY(double theorMaxDelta READ theorMaxDelta NOTIFY theorMaxDeltaChanged)
    Q_PROPERTY(QString errorText READ errorText NOTIFY errorTextChanged)

    bool busy() const;
    QString funcExpr() const;
    double a() const;
    double b() const;
    double freq() const;
    double stepQuant() const;
    QString method() const;
    QVariantList seriesX() const;
    QVariantList seriesXd() const;
    QVariantList seriesXrec() const;
    QVariantList quantLevels() const;
    QVariantList tableData() const;
    QAbstractItemModel *tableModel();
    double mse() const;
    double maxDelta() const;
    double theorMaxDelta() const;
    QString errorText() const;

    void setFuncExpr(const QString &value);
    void setA(double value);
    void setB(double value);
    void setFreq(double value);
    void setStepQuant(double value);
    Q_INVOKABLE void setMethod(QString value);

    Q_INVOKABLE void compute();
    Q_INVOKABLE QString validateExpr(const QString &value) const;
    Q_INVOKABLE QString validateNumber(const QString &value) const;
    Q_INVOKABLE QString setBounds(const QString &aText, const QString &bText);

signals:
    void busyChanged();
    void funcExprChanged();
    void aChanged();
    void bChanged();
    void freqChanged();
    void stepQuantChanged();
    void methodChanged();
    void seriesXChanged();
    void seriesXdChanged();
    void seriesXrecChanged();
    void quantLevelsChanged();
    void tableDataChanged();
    void mseChanged();
    void maxDeltaChanged();
    void theorMaxDeltaChanged();
    void errorTextChanged();

private:
    void onComputationFinished();
    void setBusy(bool value);
    void setErrorText(const QString &value);

    bool m_busy = false;
    QString m_funcExpr = QStringLiteral("sin(t)");
    double m_a = 0.0;
    double m_b = 6.283185307179586;
    double m_freq = 8.0;
    double m_stepQuant = 0.2;
    QString m_method = QStringLiteral("kotelnikov");

    QVariantList m_seriesX;
    QVariantList m_seriesXd;
    QVariantList m_seriesXrec;
    QVariantList m_quantLevels;
    QVariantList m_tableData;
    Lab6TableModel m_tableModel;
    double m_mse = 0.0;
    double m_maxDelta = 0.0;
    double m_theorMaxDelta = 0.0;
    QString m_errorText;

    QFutureWatcher<QVariantMap> m_watcher;
};
