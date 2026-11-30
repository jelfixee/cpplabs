#include "Lab1Controller.h"

#include <cmath>

#include "core/labs/lab1/Lab1Algo.h"

namespace {
constexpr double kPi = 3.14159265358979323846;
constexpr int kSampleCount = 240;
}

Lab1Controller::Lab1Controller(QObject *parent)
    : QObject(parent)
    , m_expr1(QStringLiteral("sin(x)"))
    , m_expr2(QStringLiteral("cos(x)"))
    , m_arg(QStringLiteral("45"))
    , m_resultText(QStringLiteral("Введите данные и нажмите «Вычислить»"))
{
}

QString Lab1Controller::expr1() const
{
    return m_expr1;
}

QString Lab1Controller::expr2() const
{
    return m_expr2;
}

QString Lab1Controller::arg() const
{
    return m_arg;
}

bool Lab1Controller::degrees() const
{
    return m_degrees;
}

QVariantList Lab1Controller::points1() const
{
    return m_points1;
}

QVariantList Lab1Controller::points2() const
{
    return m_points2;
}

double Lab1Controller::markerX() const
{
    return m_markerX;
}

double Lab1Controller::markerY1() const
{
    return m_markerY1;
}

double Lab1Controller::markerY2() const
{
    return m_markerY2;
}

QString Lab1Controller::resultText() const
{
    return m_resultText;
}

void Lab1Controller::setExpr1(const QString &value)
{
    if (m_expr1 == value) {
        return;
    }
    m_expr1 = value;
    emit expr1Changed();
}

void Lab1Controller::setExpr2(const QString &value)
{
    if (m_expr2 == value) {
        return;
    }
    m_expr2 = value;
    emit expr2Changed();
}

void Lab1Controller::setArg(const QString &value)
{
    if (m_arg == value) {
        return;
    }
    m_arg = value;
    emit argChanged();
}

void Lab1Controller::setDegrees(bool value)
{
    if (m_degrees == value) {
        return;
    }
    m_degrees = value;
    emit degreesChanged();
}

void Lab1Controller::compute()
{
    const QString error = validate();
    if (!error.isEmpty()) {
        setPoints1({});
        setPoints2({});
        setMarkers(0.0, 0.0, 0.0);
        setResultText(QStringLiteral("Ошибка: %1").arg(error));
        return;
    }

    bool argOk = false;
    const double arg = argumentValue(&argOk);
    if (!argOk) {
        setResultText(QStringLiteral("Ошибка: неверный аргумент"));
        return;
    }

    const double z1 = Lab1Algo::evalFunction(m_expr1, arg, m_degrees);
    const double z2 = Lab1Algo::evalFunction(m_expr2, arg, m_degrees);
    if (!std::isfinite(z1) || !std::isfinite(z2)) {
        setPoints1({});
        setPoints2({});
        setMarkers(0.0, 0.0, 0.0);
        setResultText(QStringLiteral("Ошибка: не удалось вычислить значение функций"));
        return;
    }

    const bool equal = Lab1Algo::compareValues(z1, z2);
    setMarkers(arg, z1, z2);
    setResultText(QStringLiteral("z1 = %1, z2 = %2, равны: %3")
                      .arg(QString::number(z1, 'g', 10),
                           QString::number(z2, 'g', 10),
                           equal ? QStringLiteral("да") : QStringLiteral("нет")));

    const double from = m_degrees ? -360.0 : -2.0 * kPi;
    const double to = m_degrees ? 360.0 : 2.0 * kPi;
    setPoints1(toVariantList(Lab1Algo::sampleFunction(m_expr1, from, to, kSampleCount, m_degrees)));
    setPoints2(toVariantList(Lab1Algo::sampleFunction(m_expr2, from, to, kSampleCount, m_degrees)));
}

QString Lab1Controller::validate()
{
    const QString expr1Error = validateExpr1();
    if (!expr1Error.isEmpty()) {
        return expr1Error;
    }
    const QString expr2Error = validateExpr2();
    if (!expr2Error.isEmpty()) {
        return expr2Error;
    }
    return validateArg();
}

QString Lab1Controller::validateExpr1() const
{
    const QString emptyError = m_validator.validateNotEmpty(m_expr1);
    if (!emptyError.isEmpty()) {
        return QStringLiteral("Выражение 1 не может быть пустым");
    }

    bool argOk = false;
    const double arg = argumentValue(&argOk);
    const QString error = m_validator.validateFunction(m_expr1, argOk ? arg : 1.0);
    if (error.isEmpty()) {
        return {};
    }
    return QStringLiteral("Выражение 1: %1").arg(error);
}

QString Lab1Controller::validateExpr2() const
{
    const QString emptyError = m_validator.validateNotEmpty(m_expr2);
    if (!emptyError.isEmpty()) {
        return QStringLiteral("Выражение 2 не может быть пустым");
    }

    bool argOk = false;
    const double arg = argumentValue(&argOk);
    const QString error = m_validator.validateFunction(m_expr2, argOk ? arg : 1.0);
    if (error.isEmpty()) {
        return {};
    }
    return QStringLiteral("Выражение 2: %1").arg(error);
}

QString Lab1Controller::validateArg() const
{
    const QString error = m_validator.validateNumber(m_arg);
    if (error.isEmpty()) {
        return {};
    }
    return QStringLiteral("Аргумент: %1").arg(error);
}

double Lab1Controller::argumentValue(bool *ok) const
{
    bool converted = false;
    const double value = m_arg.trimmed().toDouble(&converted);
    const bool valid = converted && std::isfinite(value);
    if (ok) {
        *ok = valid;
    }
    return valid ? value : 1.0;
}

QVariantList Lab1Controller::toVariantList(const QVector<QPointF> &points)
{
    QVariantList result;
    result.reserve(points.size());
    for (const QPointF &point : points) {
        result.append(QVariant::fromValue(point));
    }
    return result;
}

void Lab1Controller::setPoints1(const QVariantList &points)
{
    if (m_points1 == points) {
        return;
    }
    m_points1 = points;
    emit points1Changed();
}

void Lab1Controller::setPoints2(const QVariantList &points)
{
    if (m_points2 == points) {
        return;
    }
    m_points2 = points;
    emit points2Changed();
}

void Lab1Controller::setMarkers(double x, double y1, double y2)
{
    if (m_markerX == x && m_markerY1 == y1 && m_markerY2 == y2) {
        return;
    }
    m_markerX = x;
    m_markerY1 = y1;
    m_markerY2 = y2;
    emit markersChanged();
}

void Lab1Controller::setResultText(const QString &text)
{
    if (m_resultText == text) {
        return;
    }
    m_resultText = text;
    emit resultTextChanged();
}
