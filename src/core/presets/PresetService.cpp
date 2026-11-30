#include "PresetService.h"

#include <QDir>
#include <QFile>
#include <QFileInfo>
#include <QJsonArray>
#include <QJsonDocument>
#include <QJsonObject>
#include <QStandardPaths>
#include <QStringList>
#include <QUuid>

PresetService::PresetService(QObject *parent)
    : QObject(parent)
{
    ensureUserPresetsFile();
    mergeDefaultPresets();
}

QString PresetService::userPresetsPath() const
{
    const QString baseDir = QStandardPaths::writableLocation(QStandardPaths::AppDataLocation);
    return QDir(baseDir).filePath(QStringLiteral("presets.json"));
}

bool PresetService::ensureUserPresetsFile() const
{
    const QString path = userPresetsPath();
    QFileInfo info(path);
    QDir dir = info.dir();
    if (!dir.exists() && !dir.mkpath(QStringLiteral("."))) {
        return false;
    }

    if (info.exists()) {
        return true;
    }

    QFile defaultFile(QStringLiteral(":/resources/presets.json"));
    if (!defaultFile.open(QIODevice::ReadOnly)) {
        // Fallback: create empty structure if bundled resource is missing.
        QFile out(path);
        if (!out.open(QIODevice::WriteOnly | QIODevice::Truncate)) {
            return false;
        }
        out.write(QJsonDocument(QJsonObject{}).toJson(QJsonDocument::Indented));
        return true;
    }

    const QByteArray data = defaultFile.readAll();
    QFile out(path);
    if (!out.open(QIODevice::WriteOnly | QIODevice::Truncate)) {
        return false;
    }
    out.write(data);
    return true;
}

void PresetService::mergeDefaultPresets()
{
    QFile defaultFile(QStringLiteral(":/resources/presets.json"));
    if (!defaultFile.open(QIODevice::ReadOnly)) {
        return;
    }
    const QJsonDocument defaults = QJsonDocument::fromJson(defaultFile.readAll());
    if (!defaults.isObject()) {
        return;
    }

    QVariantMap all = readAll();
    bool changed = false;
    const QVariantMap defaultMap = defaults.object().toVariantMap();
    for (auto labIt = defaultMap.constBegin(); labIt != defaultMap.constEnd(); ++labIt) {
        const QVariantList defaultPresets = labIt.value().toList();
        QVariantList userPresets = all.value(labIt.key()).toList();

        QStringList knownIds;
        for (const QVariant &item : userPresets) {
            knownIds.append(item.toMap().value(QStringLiteral("id")).toString());
        }

        for (const QVariant &item : defaultPresets) {
            const QVariantMap preset = item.toMap();
            const QString id = preset.value(QStringLiteral("id")).toString();
            if (id.isEmpty() || knownIds.contains(id)) {
                continue;
            }
            userPresets.append(preset);
            knownIds.append(id);
            changed = true;
        }
        all.insert(labIt.key(), userPresets);
    }

    if (changed) {
        writeAll(all);
    }
}

QVariantMap PresetService::readAll() const
{
    if (!ensureUserPresetsFile()) {
        return {};
    }

    QFile file(userPresetsPath());
    if (!file.open(QIODevice::ReadOnly)) {
        return {};
    }

    const QByteArray data = file.readAll();
    const QJsonDocument doc = QJsonDocument::fromJson(data);
    if (!doc.isObject()) {
        return {};
    }
    return doc.object().toVariantMap();
}

bool PresetService::writeAll(const QVariantMap &data) const
{
    if (!ensureUserPresetsFile()) {
        return false;
    }

    QFile file(userPresetsPath());
    if (!file.open(QIODevice::WriteOnly | QIODevice::Truncate)) {
        return false;
    }

    const QJsonObject obj = QJsonObject::fromVariantMap(data);
    const QJsonDocument doc(obj);
    const qint64 written = file.write(doc.toJson(QJsonDocument::Indented));
    return written >= 0;
}

QVariantList PresetService::presetsForLab(const QString &labId) const
{
    const QVariantMap all = readAll();
    const QVariant value = all.value(labId);
    if (value.canConvert<QVariantList>()) {
        return value.toList();
    }
    return {};
}

QVariantMap PresetService::getPreset(const QString &labId, const QString &id) const
{
    const QVariantList presets = presetsForLab(labId);
    for (const QVariant &item : presets) {
        const QVariantMap preset = item.toMap();
        if (preset.value(QStringLiteral("id")).toString() == id) {
            return preset;
        }
    }
    return {};
}

bool PresetService::savePreset(const QString &labId, const QString &id, const QString &name, const QVariantMap &payload)
{
    if (labId.trimmed().isEmpty() || name.trimmed().isEmpty()) {
        return false;
    }

    QVariantMap all = readAll();
    QVariantList presets = all.value(labId).toList();

    const QString effectiveId = id.trimmed().isEmpty()
        ? QUuid::createUuid().toString(QUuid::WithoutBraces)
        : id.trimmed();

    QVariantMap newPreset;
    newPreset.insert(QStringLiteral("id"), effectiveId);
    newPreset.insert(QStringLiteral("name"), name.trimmed());
    newPreset.insert(QStringLiteral("payload"), payload);

    bool replaced = false;
    for (int i = 0; i < presets.size(); ++i) {
        const QVariantMap existing = presets.at(i).toMap();
        if (existing.value(QStringLiteral("id")).toString() == effectiveId) {
            presets[i] = newPreset;
            replaced = true;
            break;
        }
    }
    if (!replaced) {
        presets.append(newPreset);
    }

    all.insert(labId, presets);
    return writeAll(all);
}

bool PresetService::removePreset(const QString &labId, const QString &id)
{
    if (labId.trimmed().isEmpty() || id.trimmed().isEmpty()) {
        return false;
    }

    QVariantMap all = readAll();
    QVariantList presets = all.value(labId).toList();
    QVariantList filtered;
    filtered.reserve(presets.size());

    bool removed = false;
    for (const QVariant &item : presets) {
        const QVariantMap preset = item.toMap();
        if (preset.value(QStringLiteral("id")).toString() == id) {
            removed = true;
            continue;
        }
        filtered.append(preset);
    }

    if (!removed) {
        return false;
    }

    all.insert(labId, filtered);
    return writeAll(all);
}
