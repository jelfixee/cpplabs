#include "ValidatorService.h"

#include "core/parser/ParserService.h"

#include <QVariantMap>
#include <limits>

ValidatorService::ValidatorService(QObject *parent)
    : QObject(parent)
    , m_parser(new ParserService(this))
{
}

QString ValidatorService::validateNotEmpty(const QString &value) const
{
    if (value.trimmed().isEmpty()) {
        return QStringLiteral("Value must not be empty");
    }
    return {};
}

QString ValidatorService::validateNumber(const QString &value) const
{
    const QString trimmed = value.trimmed();
    if (trimmed.isEmpty()) {
        return QStringLiteral("Value must not be empty");
    }

    bool ok = false;
    const double parsed = trimmed.toDouble(&ok);
    if (!ok || !std::isfinite(parsed)) {
        return QStringLiteral("Value must be a valid number");
    }
    return {};
}

QString ValidatorService::validateRange(const QString &value, double min, double max) const
{
    const QString numberError = validateNumber(value);
    if (!numberError.isEmpty()) {
        return numberError;
    }

    if (min > max) {
        return QStringLiteral("Invalid range: min is greater than max");
    }

    const double parsed = value.trimmed().toDouble();
    if (parsed < min || parsed > max) {
        return QStringLiteral("Value must be in range [%1, %2]").arg(min).arg(max);
    }
    return {};
}

QString ValidatorService::validateExpression(const QString &expression) const
{
    const QString emptyError = validateNotEmpty(expression);
    if (!emptyError.isEmpty()) {
        return QStringLiteral("Expression must not be empty");
    }

    bool ok = false;
    QString error;
    m_parser->eval(expression, QVariantMap{}, ok, error);
    if (!ok) {
        return error.isEmpty() ? QStringLiteral("Invalid expression") : error;
    }
    return {};
}

QString ValidatorService::validateFunction(const QString &expression, double variableValue) const
{
    return validateFunctionVariable(expression, QStringLiteral("x"), variableValue);
}

QString ValidatorService::validateFunctionVariable(const QString &expression,
                                                   const QString &variableName,
                                                   double variableValue) const
{
    const QString emptyError = validateNotEmpty(expression);
    if (!emptyError.isEmpty()) {
        return QStringLiteral("Expression must not be empty");
    }

    QVariantMap vars;
    vars.insert(variableName.trimmed(), variableValue);

    bool ok = false;
    QString error;
    m_parser->eval(expression, vars, ok, error);
    if (!ok) {
        return error.isEmpty() ? QStringLiteral("Invalid expression") : error;
    }
    return {};
}

QString ValidatorService::validateExpressionVariables(const QString &expression,
                                                       const QVariantMap &variables) const
{
    const QString emptyError = validateNotEmpty(expression);
    if (!emptyError.isEmpty()) {
        return QStringLiteral("Expression must not be empty");
    }

    bool ok = false;
    QString error;
    m_parser->eval(expression, variables, ok, error);
    if (!ok) {
        return error.isEmpty() ? QStringLiteral("Invalid expression") : error;
    }
    return {};
}

QString ValidatorService::validateNumberExpression(const QString &value) const
{
    const QString trimmed = value.trimmed();
    if (trimmed.isEmpty()) {
        return QStringLiteral("Value must not be empty");
    }

    bool ok = false;
    QString error;
    m_parser->eval(trimmed, QVariantMap{}, ok, error);
    if (!ok) {
        return error.isEmpty() ? QStringLiteral("Value must be a valid number expression") : error;
    }
    return {};
}
