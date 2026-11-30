#include "NameAlgo.h"

#include <QRegularExpression>
#include <QVariantList>

QVariantMap NameAlgo::analyze(const QString &fullName)
{
    const QString trimmed = fullName.trimmed();
    const QStringList parts = trimmed.split(QRegularExpression(QStringLiteral("\\s+")), Qt::SkipEmptyParts);

    QString initials;
    if (parts.size() >= 2) {
        initials += parts[1].at(0).toUpper();
    }
    if (parts.size() >= 3) {
        initials += parts[2].at(0).toUpper();
    }

    QVariantList aIndexes;
    bool hasYu = false;
    for (int i = 0; i < trimmed.size(); ++i) {
        const QChar ch = trimmed.at(i);
        if (ch == QChar(u'а') || ch == QChar(u'А')) {
            aIndexes.append(i);
        }
        if (ch == QChar(u'ю') || ch == QChar(u'Ю')) {
            hasYu = true;
        }
    }

    QVariantMap result;
    result.insert(QStringLiteral("initials"), initials);
    result.insert(QStringLiteral("aIndexes"), aIndexes);
    result.insert(QStringLiteral("hasYu"), hasYu);
    result.insert(QStringLiteral("normalized"), trimmed);
    return result;
}
