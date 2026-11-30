#pragma once

#include <QString>
#include <QVariantMap>

class NameAlgo
{
public:
    static QVariantMap analyze(const QString &fullName);
    static QVariantMap analyzeWithLetters(const QString &fullName,
                                          const QString &firstLetter,
                                          const QString &secondLetter);
};
