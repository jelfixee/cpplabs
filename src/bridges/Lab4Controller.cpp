#include "Lab4Controller.h"

#include <QChar>

#include <cmath>
#include <optional>

#include "core/labs/lab4/AsciiCategoryAlgo.h"
#include "core/labs/lab4/FloatBitsAlgo.h"
#include "core/labs/lab4/HexWidthAlgo.h"
#include "core/labs/lab4/RadixConversionAlgo.h"

namespace {
QString kindText(FloatBreakdown::Kind kind)
{
    switch (kind) {
    case FloatBreakdown::Kind::Zero:
        return QStringLiteral("ноль");
    case FloatBreakdown::Kind::Subnormal:
        return QStringLiteral("ненормализованное число");
    case FloatBreakdown::Kind::Normal:
        return QStringLiteral("нормализованное число");
    case FloatBreakdown::Kind::Infinity:
        return QStringLiteral("бесконечность");
    case FloatBreakdown::Kind::NaN:
        return QStringLiteral("NaN");
    }
    return {};
}

bool isEightBinaryDigits(const QString &text)
{
    if (text.size() != 8) {
        return false;
    }
    for (const QChar &ch : text) {
        if (ch != QChar(u'0') && ch != QChar(u'1')) {
            return false;
        }
    }
    return true;
}

bool isDecimalCode(const QString &text)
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

bool parseAsciiInput(const QString &input, QChar *character, QString *error)
{
    const QString trimmed = input.trimmed();
    std::optional<QChar> parsed;

    if (input.size() == 1) {
        parsed = input.at(0);
    } else if (isEightBinaryDigits(trimmed)) {
        bool ok = false;
        const int code = trimmed.toInt(&ok, 2);
        if (ok) {
            parsed = QChar(static_cast<char16_t>(code));
        }
    } else if (isDecimalCode(trimmed)) {
        bool ok = false;
        const int code = trimmed.toInt(&ok, 10);
        if (ok && code <= 0x7f) {
            parsed = QChar(static_cast<char16_t>(code));
        } else {
            *error = QStringLiteral("Код должен быть в диапазоне 0–127");
        }
    } else {
        *error = QStringLiteral("Введите символ ASCII, 8 бит или код 0–127");
    }

    if (parsed && !AsciiCategoryAlgo::isAscii(*parsed)) {
        *error = QStringLiteral("Символ не входит в таблицу ASCII (0–127)");
    }
    if (!parsed) {
        if (error->isEmpty()) {
            *error = QStringLiteral("Некорректный ввод");
        }
        return false;
    }

    *character = *parsed;
    return true;
}
} // namespace

FloatBreakdownModel::FloatBreakdownModel(QObject *parent)
    : QAbstractTableModel(parent)
{
}

int FloatBreakdownModel::rowCount(const QModelIndex &parent) const
{
    return parent.isValid() ? 0 : m_rows.size();
}

int FloatBreakdownModel::columnCount(const QModelIndex &parent) const
{
    return parent.isValid() ? 0 : 3;
}

QVariant FloatBreakdownModel::data(const QModelIndex &index, int role) const
{
    if (role != Qt::DisplayRole || !index.isValid() || index.row() >= m_rows.size()
        || index.column() < 0 || index.column() >= 3) {
        return {};
    }
    return m_rows.at(index.row()).at(static_cast<std::size_t>(index.column()));
}

QVariant FloatBreakdownModel::headerData(int section, Qt::Orientation orientation, int role) const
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

void FloatBreakdownModel::setRows(const QVector<BreakdownRow> &rows)
{
    beginResetModel();
    m_rows = rows;
    endResetModel();
}

Lab4Controller::Lab4Controller(QObject *parent)
    : QObject(parent)
{
}

int Lab4Controller::result() const { return m_result; }
QVariantMap Lab4Controller::radixValues() const { return m_radixValues; }
QVariantMap Lab4Controller::radixConversion() const { return m_radixConversion; }
QVariantMap Lab4Controller::breakdown() const { return m_breakdown; }
QAbstractItemModel *Lab4Controller::breakdownModel()
{
    return &m_breakdownModel;
}
bool Lab4Controller::asciiResult() const { return m_asciiResult; }
QString Lab4Controller::bitsString() const { return m_bitsString; }
QString Lab4Controller::floatError() const { return m_floatError; }
QString Lab4Controller::asciiError() const { return m_asciiError; }
QString Lab4Controller::asciiCode() const { return m_asciiCode; }

QString Lab4Controller::validateFloat(QString input) const
{
    const QString trimmed = input.trimmed();
    if (!m_validator.validateNumber(trimmed).isEmpty()) {
        return QStringLiteral("Введите корректное число");
    }

    bool ok = false;
    const float value = trimmed.toFloat(&ok);
    if (!ok || !std::isfinite(value)) {
        return QStringLiteral("Число вне диапазона float");
    }
    return {};
}

QString Lab4Controller::validateAscii(QString input) const
{
    QChar character;
    QString error;
    parseAsciiInput(input, &character, &error);
    return error;
}

QString Lab4Controller::validateRadixNumber(QString input) const
{
    const QString trimmed = input.trimmed();
    if (trimmed.isEmpty()) {
        return QStringLiteral("Введите число");
    }
    bool ok = false;
    trimmed.toULongLong(&ok, 0);
    if (!ok) {
        return QStringLiteral("Введите целое число (можно 0x…)");
    }
    return {};
}

void Lab4Controller::computeHexWidth()
{
    setResult(HexWidthAlgo::hexWidth());
    m_radixValues = HexWidthAlgo::radixValues();
    emit resultChanged();
}

void Lab4Controller::convertRadix(QString input, int base)
{
    bool ok = false;
    const qulonglong value = input.trimmed().toULongLong(&ok, 0);
    if (!ok || !RadixConversionAlgo::isSupportedBase(base)) {
        QVariantMap result;
        result.insert(QStringLiteral("ok"), false);
        result.insert(QStringLiteral("error"), QStringLiteral("Некорректное число или основание"));
        setRadixConversion(result);
        return;
    }

    QVariantMap result;
    result.insert(QStringLiteral("ok"), true);
    result.insert(QStringLiteral("value"), value);
    result.insert(QStringLiteral("base"), base);
    result.insert(QStringLiteral("text"),
                  RadixConversionAlgo::convert(static_cast<std::uint64_t>(value), base));
    setRadixConversion(result);
}

void Lab4Controller::analyzeFloat(QString input)
{
    const QString trimmed = input.trimmed();
    const QString error = validateFloat(trimmed);
    if (!error.isEmpty()) {
        setBreakdown({});
        m_breakdownModel.setRows({});
        setFloatError(error);
        return;
    }

    const FloatBreakdown info = FloatBitsAlgo::analyze(trimmed.toFloat());
    QVariantMap data;
    data.insert(QStringLiteral("value"), trimmed);
    data.insert(QStringLiteral("bits"), QString::number(info.bits, 16).toUpper().rightJustified(8, QChar(u'0')));
    data.insert(QStringLiteral("bitsString"), QString::fromStdString(info.bits_string));
    data.insert(QStringLiteral("sign"), info.sign);
    data.insert(QStringLiteral("signBits"), QString::fromStdString(info.sign_bits));
    data.insert(QStringLiteral("exponent"), info.exponent);
    data.insert(QStringLiteral("exponentBits"), QString::fromStdString(info.exponent_bits));
    data.insert(QStringLiteral("mantissa"), info.mantissa);
    data.insert(QStringLiteral("mantissaBits"), QString::fromStdString(info.mantissa_bits));
    data.insert(QStringLiteral("unbiasedExponent"), info.unbiased_exponent);
    data.insert(QStringLiteral("normalizedMantissa"), static_cast<double>(info.normalized_mantissa));
    data.insert(QStringLiteral("reconstructed"), static_cast<double>(info.reconstructed));
    data.insert(QStringLiteral("kind"), kindText(info.kind));

    QVector<BreakdownRow> rows;
    rows.append({ QStringLiteral("Число"), {}, data.value(QStringLiteral("value")).toString() });
    rows.append({ QStringLiteral("Все 32 бита"), data.value(QStringLiteral("bitsString")).toString(),
                  data.value(QStringLiteral("bits")).toString() });
    rows.append({ QStringLiteral("Знак"), data.value(QStringLiteral("signBits")).toString(),
                  QString::number(info.sign) });
    rows.append({ QStringLiteral("Экспонента (8 бит)"), data.value(QStringLiteral("exponentBits")).toString(),
                  QString::number(info.exponent) });
    rows.append({ QStringLiteral("Мантисса (23 бита)"), data.value(QStringLiteral("mantissaBits")).toString(),
                  QString::number(info.mantissa) });
    rows.append({ QStringLiteral("Экспонента без смещения"), {}, QString::number(info.unbiased_exponent) });
    rows.append({ QStringLiteral("Нормализованная мантисса"), {},
                  QString::number(info.normalized_mantissa, 'f', 8) });
    rows.append({ QStringLiteral("Восстановлено из битов"), {},
                  QString::number(info.reconstructed, 'g', 9) });
    rows.append({ QStringLiteral("Тип числа"), {}, data.value(QStringLiteral("kind")).toString() });
    m_breakdownModel.setRows(rows);

    setBreakdown(data);
    setFloatError({});
}

void Lab4Controller::analyzeAscii(QString input)
{
    QChar character;
    QString error;
    if (!parseAsciiInput(input, &character, &error)) {
        setAsciiResult(false);
        setBitsString({});
        setAsciiCode({});
        setAsciiError(error);
        return;
    }

    setAsciiResult(AsciiCategoryAlgo::isControlOrDel(character));
    setBitsString(AsciiCategoryAlgo::bitsString(character));
    setAsciiCode(QString::number(character.unicode()));
    setAsciiError({});
}

void Lab4Controller::setResult(int value)
{
    if (m_result == value) return;
    m_result = value;
    emit resultChanged();
}

void Lab4Controller::setRadixConversion(const QVariantMap &value)
{
    if (m_radixConversion == value) {
        return;
    }
    m_radixConversion = value;
    emit radixConversionChanged();
}

void Lab4Controller::setBreakdown(const QVariantMap &value)
{
    if (m_breakdown == value) return;
    m_breakdown = value;
    emit breakdownChanged();
}

void Lab4Controller::setAsciiResult(bool value)
{
    if (m_asciiResult == value) return;
    m_asciiResult = value;
    emit asciiResultChanged();
}

void Lab4Controller::setBitsString(const QString &value)
{
    if (m_bitsString == value) return;
    m_bitsString = value;
    emit bitsStringChanged();
}

void Lab4Controller::setFloatError(const QString &value)
{
    if (m_floatError == value) return;
    m_floatError = value;
    emit floatErrorChanged();
}

void Lab4Controller::setAsciiError(const QString &value)
{
    if (m_asciiError == value) return;
    m_asciiError = value;
    emit asciiErrorChanged();
}

void Lab4Controller::setAsciiCode(const QString &value)
{
    if (m_asciiCode == value) return;
    m_asciiCode = value;
    emit asciiCodeChanged();
}
