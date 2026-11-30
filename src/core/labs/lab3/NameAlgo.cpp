#include "NameAlgo.h"

#include <QRegularExpression>
#include <QVariantList>

QVariantMap NameAlgo::analyze(const QString &fullName)
{
    return analyzeWithLetters(fullName, QStringLiteral("а"), QStringLiteral("ю"));
}

QVariantMap NameAlgo::analyzeWithLetters(const QString &fullName,
                                         const QString &firstLetter,
                                         const QString &secondLetter)
{
    const QString trimmed = fullName.trimmed();
    const QStringList parts = trimmed.split(QRegularExpression(QStringLiteral("\\s+")), Qt::SkipEmptyParts);

    QString initials;
    if (parts.size() >= 2 && !parts[1].isEmpty()) {
        initials += parts[1].at(0).toUpper();
    }
    if (parts.size() >= 3 && !parts[2].isEmpty()) {
        initials += parts[2].at(0).toUpper();
    }

    const QString first = firstLetter.trimmed().toLower();
    const QString second = secondLetter.trimmed().toLower();
    QVariantList firstIndexes;
    QVariantList secondIndexes;
    for (int i = 0; i < trimmed.size(); ++i) {
        const QChar lower = trimmed.at(i).toLower();
        if (!first.isEmpty() && lower == first.at(0)) {
            firstIndexes.append(i);
        }
        if (!second.isEmpty() && lower == second.at(0)) {
            secondIndexes.append(i);
        }
    }

    QVariantMap result;
    result.insert(QStringLiteral("initials"), initials);
    result.insert(QStringLiteral("aIndexes"), firstIndexes);
    result.insert(QStringLiteral("letter1Indexes"), firstIndexes);
    result.insert(QStringLiteral("letter2Indexes"), secondIndexes);
    result.insert(QStringLiteral("hasYu"), !secondIndexes.isEmpty());
    result.insert(QStringLiteral("letter1"), firstLetter.trimmed());
    result.insert(QStringLiteral("letter2"), secondLetter.trimmed());
    result.insert(QStringLiteral("normalized"), trimmed);
    return result;
}
