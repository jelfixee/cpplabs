#include "Lab5Controller.h"

#include <QChar>

#include <cmath>
#include <cstdint>
#include <limits>

#include "core/labs/lab5/DoubleBuildAlgo.h"

namespace {
QString kindText(DoubleBreakdown::Kind kind)
{
    switch (kind) {
    case DoubleBreakdown::Kind::Zero:
        return QStringLiteral("ноль");
    case DoubleBreakdown::Kind::Subnormal:
        return QStringLiteral("ненормализованное число");
    case DoubleBreakdown::Kind::Normal:
        return QStringLiteral("нормализованное число");
    case DoubleBreakdown::Kind::Infinity:
        return QStringLiteral("бесконечность");
    case DoubleBreakdown::Kind::NaN:
        return QStringLiteral("NaN");
    }
    return {};
}

bool isDigitsOnly(const QString &text)
{
    if (text.isEmpty()) {
        return false;
    }
    for (const QChar &ch : text) {
        if (ch < QChar(u'0') || ch > QChar(u'9')) {
            return false;
        }
    }
    return true;
}
} // namespace

DoubleBreakdownModel::DoubleBreakdownModel(QObject *parent)
    : QAbstractTableModel(parent)
{
}

int DoubleBreakdownModel::rowCount(const QModelIndex &parent) const
{
    return parent.isValid() ? 0 : m_rows.size();
}

int DoubleBreakdownModel::columnCount(const QModelIndex &parent) const
{
    return parent.isValid() ? 0 : 3;
}

QVariant DoubleBreakdownModel::data(const QModelIndex &index, int role) const
{
    if (role != Qt::DisplayRole || !index.isValid() || index.row() >= m_rows.size()
        || index.column() < 0 || index.column() >= 3) {
        return {};
    }
    return m_rows.at(index.row()).at(static_cast<std::size_t>(index.column()));
}

QVariant DoubleBreakdownModel::headerData(int section, Qt::Orientation orientation, int role) const
{
    if (role != Qt::DisplayRole || orientation != Qt::Horizontal) {
        return QAbstractTableModel::headerData(section, orientation, role);
    }
    switch (section) {
    case 0: return QStringLiteral("Поле");
    case 1: return QStringLiteral("Биты");
    case 2: return QStringLiteral("Значение");
    default: return {};
    }
}

void DoubleBreakdownModel::setRows(const QVector<BreakdownRow> &rows)
{
    beginResetModel();
    m_rows = rows;
    endResetModel();
}

Lab5Controller::Lab5Controller(QObject *parent)
    : QObject(parent)
{
}

QVariantMap Lab5Controller::breakdown() const { return m_breakdown; }
QAbstractItemModel *Lab5Controller::breakdownModel() { return &m_breakdownModel; }
QString Lab5Controller::bitsString() const { return m_bitsString; }
double Lab5Controller::decimalValue() const { return m_decimalValue; }
QString Lab5Controller::errorText() const { return m_errorText; }

QString Lab5Controller::validateDecimal(QString input) const
{
    const QString trimmed = input.trimmed();
    if (!m_validator.validateNumber(trimmed).isEmpty()) {
        return QStringLiteral("Введите корректное десятичное число");
    }
    bool ok = false;
    const double value = trimmed.toDouble(&ok);
    if (!ok || !std::isfinite(value)) {
        return QStringLiteral("Число вне диапазона double или не конечное");
    }
    return {};
}

QString Lab5Controller::validateParts(QString sign, QString intPart, QString fractPart) const
{
    const QString signTrimmed = sign.trimmed();
    const QString intTrimmed = intPart.trimmed();
    const QString fractTrimmed = fractPart.trimmed();

    if (signTrimmed != QStringLiteral("0") && signTrimmed != QStringLiteral("1")
        && signTrimmed != QStringLiteral("+") && signTrimmed != QStringLiteral("-")) {
        return QStringLiteral("Знак: 0/1 или +/-");
    }
    if (!isDigitsOnly(intTrimmed)) {
        return QStringLiteral("Целая часть должна содержать только цифры");
    }
    if (!fractTrimmed.isEmpty() && !isDigitsOnly(fractTrimmed)) {
        return QStringLiteral("Дробная часть должна содержать только цифры");
    }
    if (fractTrimmed.size() > 18) {
        return QStringLiteral("Слишком длинная дробная часть (макс. 18 цифр)");
    }

    bool ok = false;
    const auto intValue = intTrimmed.toULongLong(&ok);
    if (!ok) {
        return QStringLiteral("Целая часть слишком большая");
    }
    Q_UNUSED(intValue);
    if (!fractTrimmed.isEmpty()) {
        const auto fractValue = fractTrimmed.toULongLong(&ok);
        if (!ok) {
            return QStringLiteral("Дробная часть слишком большая");
        }
        Q_UNUSED(fractValue);
    }
    return {};
}

void Lab5Controller::build(QString sign, QString intPart, QString fractPartString)
{
    const QString error = validateParts(sign, intPart, fractPartString);
    if (!error.isEmpty()) {
        setErrorText(error);
        return;
    }

    const QString signTrimmed = sign.trimmed();
    const QString intTrimmed = intPart.trimmed();
    const QString fractTrimmed = fractPartString.trimmed();

    const std::uint64_t signBit =
        (signTrimmed == QStringLiteral("1") || signTrimmed == QStringLiteral("-")) ? 1u : 0u;
    const std::uint64_t intValue = intTrimmed.toULongLong();
    const std::uint64_t fractValue = fractTrimmed.isEmpty() ? 0u : fractTrimmed.toULongLong();
    const int digitsCount = fractTrimmed.size();

    const std::uint64_t bits = DoubleBuildAlgo::buildDouble(signBit, intValue, fractValue, digitsCount);
    const QString source = (signBit ? QStringLiteral("-") : QStringLiteral(""))
                           + intTrimmed
                           + (digitsCount > 0 ? QStringLiteral(".") + fractTrimmed : QString());
    applyBits(bits, source);
    setErrorText({});
}

void Lab5Controller::parse(QString decimalString)
{
    const QString error = validateDecimal(decimalString);
    if (!error.isEmpty()) {
        setErrorText(error);
        return;
    }

    const double value = decimalString.trimmed().toDouble();
    std::uint64_t bits = 0;
    static_assert(sizeof(double) == sizeof(std::uint64_t), "IEEE-754 double expected");
    std::memcpy(&bits, &value, sizeof(bits));
    applyBits(bits, decimalString.trimmed());
    setErrorText({});
}

void Lab5Controller::applyBits(std::uint64_t bits, const QString &sourceValue)
{
    const DoubleBreakdown info = DoubleBuildAlgo::analyze(bits);

    QVariantMap data;
    data.insert(QStringLiteral("source"), sourceValue);
    data.insert(QStringLiteral("bits"), QString::number(static_cast<qulonglong>(info.bits), 16)
                                           .toUpper().rightJustified(16, QChar(u'0')));
    data.insert(QStringLiteral("bitsString"), QString::fromStdString(info.bits_string));
    data.insert(QStringLiteral("sign"), static_cast<qulonglong>(info.sign));
    data.insert(QStringLiteral("signBits"), QString::fromStdString(info.sign_bits));
    data.insert(QStringLiteral("exponent"), static_cast<qulonglong>(info.exponent));
    data.insert(QStringLiteral("exponentBits"), QString::fromStdString(info.exponent_bits));
    data.insert(QStringLiteral("mantissa"), QString::number(static_cast<qulonglong>(info.mantissa), 16)
                                                .toUpper());
    data.insert(QStringLiteral("mantissaBits"), QString::fromStdString(info.mantissa_bits));
    data.insert(QStringLiteral("unbiasedExponent"), info.unbiased_exponent);
    data.insert(QStringLiteral("normalizedMantissa"), info.normalized_mantissa);
    data.insert(QStringLiteral("reconstructed"), info.reconstructed);
    data.insert(QStringLiteral("kind"), kindText(info.kind));

    QVector<DoubleBreakdownModel::BreakdownRow> rows;
    rows.append({ QStringLiteral("Исходное значение"), {}, sourceValue });
    rows.append({ QStringLiteral("Все 64 бита"), data.value(QStringLiteral("bitsString")).toString(),
                  data.value(QStringLiteral("bits")).toString() });
    rows.append({ QStringLiteral("Знак"), data.value(QStringLiteral("signBits")).toString(),
                  QString::number(info.sign) });
    rows.append({ QStringLiteral("Экспонента (11 бит)"), data.value(QStringLiteral("exponentBits")).toString(),
                  QString::number(static_cast<qulonglong>(info.exponent)) });
    rows.append({ QStringLiteral("Мантисса (52 бита)"), data.value(QStringLiteral("mantissaBits")).toString(),
                  data.value(QStringLiteral("mantissa")).toString() });
    rows.append({ QStringLiteral("Экспонента без смещения"), {}, QString::number(info.unbiased_exponent) });
    rows.append({ QStringLiteral("Нормализованная мантисса"), {},
                  QString::number(info.normalized_mantissa, 'g', 17) });
    rows.append({ QStringLiteral("Восстановлено из битов"), {},
                  QString::number(info.reconstructed, 'g', 17) });
    rows.append({ QStringLiteral("Тип числа"), {}, data.value(QStringLiteral("kind")).toString() });
    m_breakdownModel.setRows(rows);

    setBreakdown(data);
    setBitsString(data.value(QStringLiteral("bitsString")).toString());
    setDecimalValue(info.reconstructed);
}

void Lab5Controller::setBreakdown(const QVariantMap &value)
{
    if (m_breakdown == value) return;
    m_breakdown = value;
    emit breakdownChanged();
}

void Lab5Controller::setBitsString(const QString &value)
{
    if (m_bitsString == value) return;
    m_bitsString = value;
    emit bitsStringChanged();
}

void Lab5Controller::setDecimalValue(double value)
{
    if (m_decimalValue == value) return;
    m_decimalValue = value;
    emit decimalValueChanged();
}

void Lab5Controller::setErrorText(const QString &value)
{
    if (m_errorText == value) return;
    m_errorText = value;
    emit errorTextChanged();
}
