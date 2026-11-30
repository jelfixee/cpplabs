#include "Lab6Controller.h"

#include <QtConcurrent/QtConcurrentRun>

#include <cmath>

#include "core/labs/lab6/SignalAlgo.h"
#include "core/validation/ValidatorService.h"

Lab6TableModel::Lab6TableModel(QObject *parent)
    : QAbstractTableModel(parent)
{
}

int Lab6TableModel::rowCount(const QModelIndex &parent) const
{
    return parent.isValid() ? 0 : m_rows.size();
}

int Lab6TableModel::columnCount(const QModelIndex &parent) const
{
    return parent.isValid() ? 0 : 5;
}

QVariant Lab6TableModel::data(const QModelIndex &index, int role) const
{
    if (!index.isValid() || role != Qt::DisplayRole || index.row() < 0 || index.row() >= m_rows.size()) {
        return {};
    }
    const QVariantMap row = m_rows.at(index.row()).toMap();
    switch (index.column()) {
    case 0: return row.value(QStringLiteral("index"));
    case 1: return QString::number(row.value(QStringLiteral("t")).toDouble(), 'g', 6);
    case 2: return QString::number(row.value(QStringLiteral("original")).toDouble(), 'g', 6);
    case 3: return QString::number(row.value(QStringLiteral("quantized")).toDouble(), 'g', 6);
    case 4: return QString::number(row.value(QStringLiteral("delta")).toDouble(), 'g', 6);
    default: return {};
    }
}

QVariant Lab6TableModel::headerData(int section, Qt::Orientation orientation, int role) const
{
    if (role != Qt::DisplayRole || orientation != Qt::Horizontal) {
        return QAbstractTableModel::headerData(section, orientation, role);
    }
    switch (section) {
    case 0: return QStringLiteral("#");
    case 1: return QStringLiteral("t");
    case 2: return QStringLiteral("Исходный");
    case 3: return QStringLiteral("Квантованный");
    case 4: return QStringLiteral("|Δ|");
    default: return {};
    }
}

void Lab6TableModel::setRows(const QVariantList &rows)
{
    beginResetModel();
    m_rows = rows;
    endResetModel();
}

Lab6Controller::Lab6Controller(QObject *parent)
    : QObject(parent)
{
    connect(&m_watcher, &QFutureWatcher<QVariantMap>::finished,
            this, &Lab6Controller::onComputationFinished);
}

bool Lab6Controller::busy() const { return m_busy; }
QString Lab6Controller::funcExpr() const { return m_funcExpr; }
double Lab6Controller::a() const { return m_a; }
double Lab6Controller::b() const { return m_b; }
double Lab6Controller::freq() const { return m_freq; }
double Lab6Controller::stepQuant() const { return m_stepQuant; }
QString Lab6Controller::method() const { return m_method; }
QVariantList Lab6Controller::seriesX() const { return m_seriesX; }
QVariantList Lab6Controller::seriesXd() const { return m_seriesXd; }
QVariantList Lab6Controller::seriesXrec() const { return m_seriesXrec; }
QVariantList Lab6Controller::quantLevels() const { return m_quantLevels; }
QVariantList Lab6Controller::tableData() const { return m_tableData; }
QAbstractItemModel *Lab6Controller::tableModel() { return &m_tableModel; }
double Lab6Controller::mse() const { return m_mse; }
double Lab6Controller::maxDelta() const { return m_maxDelta; }
double Lab6Controller::theorMaxDelta() const { return m_theorMaxDelta; }
QString Lab6Controller::errorText() const { return m_errorText; }

void Lab6Controller::setFuncExpr(const QString &value)
{
    if (m_funcExpr == value) return;
    m_funcExpr = value;
    emit funcExprChanged();
}

void Lab6Controller::setA(double value)
{
    if (qFuzzyCompare(m_a, value)) return;
    m_a = value;
    emit aChanged();
}

void Lab6Controller::setB(double value)
{
    if (qFuzzyCompare(m_b, value)) return;
    m_b = value;
    emit bChanged();
}

void Lab6Controller::setFreq(double value)
{
    if (qFuzzyCompare(m_freq, value)) return;
    m_freq = value;
    emit freqChanged();
}

void Lab6Controller::setStepQuant(double value)
{
    if (qFuzzyCompare(m_stepQuant, value)) return;
    m_stepQuant = value;
    emit stepQuantChanged();
}

void Lab6Controller::setMethod(QString value)
{
    const QString normalized = value.trimmed();
    if (m_method == normalized) return;
    m_method = normalized;
    emit methodChanged();
}

QString Lab6Controller::validateExpr(const QString &value) const
{
    ValidatorService v;
    const QString empty = v.validateNotEmpty(value);
    if (!empty.isEmpty()) return QStringLiteral("Функция не может быть пустой");
    const QString exprErr = v.validateExpression(value);
    if (!exprErr.isEmpty()) return exprErr;
    return {};
}

QString Lab6Controller::validateNumber(const QString &value) const
{
    ValidatorService v;
    return v.validateNumber(value);
}

void Lab6Controller::compute()
{
    if (m_busy) {
        return;
    }

    if (m_funcExpr.trimmed().isEmpty()) {
        setErrorText(QStringLiteral("Введите функцию"));
        return;
    }
    if (!std::isfinite(m_a) || !std::isfinite(m_b) || !(m_b > m_a)) {
        setErrorText(QStringLiteral("Интервал должен быть конечным и b > a"));
        return;
    }
    if (!std::isfinite(m_freq) || m_freq <= 0.0) {
        setErrorText(QStringLiteral("Частота должна быть > 0"));
        return;
    }
    if (!std::isfinite(m_stepQuant) || m_stepQuant <= 0.0) {
        setErrorText(QStringLiteral("Шаг квантования должен быть > 0"));
        return;
    }

    setErrorText({});
    setBusy(true);

    const QString expr = m_funcExpr;
    const double a = m_a;
    const double b = m_b;
    const double freq = m_freq;
    const double stepQuant = m_stepQuant;
    const QString method = m_method;

    auto future = QtConcurrent::run([expr, a, b, freq, stepQuant, method]() {
        return SignalAlgo::analyze(expr, a, b, freq, stepQuant, method);
    });
    m_watcher.setFuture(future);
}

void Lab6Controller::onComputationFinished()
{
    setBusy(false);
    const QVariantMap result = m_watcher.result();
    if (!result.value(QStringLiteral("ok")).toBool()) {
        setErrorText(result.value(QStringLiteral("error"), QStringLiteral("Ошибка вычисления")).toString());
        return;
    }

    m_seriesX = result.value(QStringLiteral("original")).toList();
    emit seriesXChanged();
    m_seriesXd = result.value(QStringLiteral("sampled")).toList();
    emit seriesXdChanged();
    m_seriesXrec = result.value(QStringLiteral("reconstructed")).toList();
    emit seriesXrecChanged();
    m_quantLevels = result.value(QStringLiteral("quantLevels")).toList();
    emit quantLevelsChanged();
    m_tableData = result.value(QStringLiteral("table")).toList();
    m_tableModel.setRows(m_tableData);
    emit tableDataChanged();
    m_mse = result.value(QStringLiteral("mse")).toDouble();
    emit mseChanged();
    m_maxDelta = result.value(QStringLiteral("maxDelta")).toDouble();
    emit maxDeltaChanged();
    m_theorMaxDelta = result.value(QStringLiteral("theorMaxDelta")).toDouble();
    emit theorMaxDeltaChanged();
    setErrorText({});
}

void Lab6Controller::setBusy(bool value)
{
    if (m_busy == value) return;
    m_busy = value;
    emit busyChanged();
}

void Lab6Controller::setErrorText(const QString &value)
{
    if (m_errorText == value) return;
    m_errorText = value;
    emit errorTextChanged();
}
