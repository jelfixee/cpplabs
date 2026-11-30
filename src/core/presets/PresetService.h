#pragma once

#include <QObject>
#include <QtQml/qqmlregistration.h>
#include <QString>
#include <QVariantList>
#include <QVariantMap>

class PresetService : public QObject
{
    Q_OBJECT
    QML_ELEMENT
    QML_SINGLETON

public:
    explicit PresetService(QObject *parent = nullptr);

    Q_INVOKABLE QVariantList presetsForLab(const QString &labId) const;
    Q_INVOKABLE QVariantMap getPreset(const QString &labId, const QString &id) const;
    Q_INVOKABLE bool savePreset(const QString &labId, const QString &id, const QString &name, const QVariantMap &payload);
    Q_INVOKABLE bool removePreset(const QString &labId, const QString &id);

private:
    QString userPresetsPath() const;
    bool ensureUserPresetsFile() const;
    void mergeDefaultPresets();
    QVariantMap readAll() const;
    bool writeAll(const QVariantMap &data) const;
};
