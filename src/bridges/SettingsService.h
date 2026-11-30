#pragma once

#include <QObject>
#include <QString>
#include <QtQml/qqmlregistration.h>

class SettingsService : public QObject
{
    Q_OBJECT
    QML_ELEMENT
    QML_SINGLETON

public:
    explicit SettingsService(QObject *parent = nullptr);

    static SettingsService *instance();

    Q_PROPERTY(QString cxx2flowPath READ cxx2flowPath WRITE setCxx2flowPath NOTIFY cxx2flowPathChanged)
    Q_PROPERTY(QString dotPath READ dotPath WRITE setDotPath NOTIFY dotPathChanged)
    Q_PROPERTY(QString theme READ theme WRITE setTheme NOTIFY themeChanged)

    QString cxx2flowPath() const;
    QString dotPath() const;
    QString theme() const;

    void setCxx2flowPath(const QString &value);
    void setDotPath(const QString &value);
    void setTheme(const QString &value);

    Q_INVOKABLE void resetDefaults();

signals:
    void cxx2flowPathChanged();
    void dotPathChanged();
    void themeChanged();

private:
    static QString normalized(const QString &value, const QString &fallback);

    static SettingsService *s_instance;

    QString m_cxx2flowPath;
    QString m_dotPath;
    QString m_theme;
};
