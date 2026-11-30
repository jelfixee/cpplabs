#pragma once

#include <QString>
#include <QVariantMap>

class NameAlgo
{
public:
    static QVariantMap analyze(const QString &fullName);
};
