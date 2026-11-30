#pragma once

#include <QObject>
#include <QtQml/qqmlregistration.h>
#include <QString>
#include <QVariantMap>

#include <memory>

namespace mu {
class Parser;
}

class ParserService : public QObject
{
    Q_OBJECT
    QML_ELEMENT
    QML_SINGLETON

public:
    explicit ParserService(QObject *parent = nullptr);
    ~ParserService() override;

    // QML-friendly API.
    Q_INVOKABLE QVariantMap evalExpression(const QString &expression, const QVariantMap &vars = {});

    // C++/tests API.
    double eval(const QString &expression, const QVariantMap &vars, bool &ok, QString &error);

private:
    std::unique_ptr<mu::Parser> m_parser;
};
