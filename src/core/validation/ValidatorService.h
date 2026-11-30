#pragma once

#include <QObject>
#include <QtQml/qqmlregistration.h>
#include <QString>

class ParserService;

class ValidatorService : public QObject
{
    Q_OBJECT
    QML_ELEMENT
    QML_SINGLETON

public:
    explicit ValidatorService(QObject *parent = nullptr);

    Q_INVOKABLE QString validateNumber(const QString &value) const;
    Q_INVOKABLE QString validateRange(const QString &value, double min, double max) const;
    Q_INVOKABLE QString validateExpression(const QString &expression) const;
    Q_INVOKABLE QString validateFunction(const QString &expression, double variableValue) const;
    Q_INVOKABLE QString validateNotEmpty(const QString &value) const;

private:
    ParserService *m_parser = nullptr;
};
