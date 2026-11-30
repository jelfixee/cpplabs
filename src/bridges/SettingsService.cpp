#include "SettingsService.h"

#include <QSettings>

namespace {
constexpr char kOrganization[] = "LabSuite";
constexpr char kApplication[] = "LabSuite";
constexpr char kCxx2FlowKey[] = "cxx2flow/path";
constexpr char kDotKey[] = "graphviz/dot";
constexpr char kThemeKey[] = "ui/theme";
constexpr char kDefaultCxx2Flow[] = "cxx2flow";
constexpr char kDefaultDot[] = "dot";
constexpr char kDefaultTheme[] = "dark";
}

SettingsService *SettingsService::s_instance = nullptr;

SettingsService::SettingsService(QObject *parent)
    : QObject(parent)
{
    s_instance = this;

    QSettings settings(QSettings::UserScope,
                       QString::fromLatin1(kOrganization),
                       QString::fromLatin1(kApplication));
    m_cxx2flowPath = settings.value(QString::fromLatin1(kCxx2FlowKey),
                                    QString::fromLatin1(kDefaultCxx2Flow)).toString();
    m_dotPath = settings.value(QString::fromLatin1(kDotKey),
                               QString::fromLatin1(kDefaultDot)).toString();
    m_theme = settings.value(QString::fromLatin1(kThemeKey),
                             QString::fromLatin1(kDefaultTheme)).toString().toLower();
    if (m_theme != QStringLiteral("light") && m_theme != QStringLiteral("dark")) {
        m_theme = QString::fromLatin1(kDefaultTheme);
    }
}

SettingsService *SettingsService::instance()
{
    return s_instance;
}

QString SettingsService::cxx2flowPath() const
{
    return m_cxx2flowPath;
}

QString SettingsService::dotPath() const
{
    return m_dotPath;
}

QString SettingsService::theme() const
{
    return m_theme;
}

QString SettingsService::normalized(const QString &value, const QString &fallback)
{
    const QString trimmed = value.trimmed();
    return trimmed.isEmpty() ? fallback : trimmed;
}

void SettingsService::setCxx2flowPath(const QString &value)
{
    const QString next = normalized(value, QString::fromLatin1(kDefaultCxx2Flow));
    if (m_cxx2flowPath == next) {
        return;
    }
    m_cxx2flowPath = next;
    QSettings settings(QSettings::UserScope,
                       QString::fromLatin1(kOrganization),
                       QString::fromLatin1(kApplication));
    settings.setValue(QString::fromLatin1(kCxx2FlowKey), m_cxx2flowPath);
    emit cxx2flowPathChanged();
}

void SettingsService::setDotPath(const QString &value)
{
    const QString next = normalized(value, QString::fromLatin1(kDefaultDot));
    if (m_dotPath == next) {
        return;
    }
    m_dotPath = next;
    QSettings settings(QSettings::UserScope,
                       QString::fromLatin1(kOrganization),
                       QString::fromLatin1(kApplication));
    settings.setValue(QString::fromLatin1(kDotKey), m_dotPath);
    emit dotPathChanged();
}

void SettingsService::setTheme(const QString &value)
{
    QString next = value.trimmed().toLower();
    if (next != QStringLiteral("light") && next != QStringLiteral("dark")) {
        next = QString::fromLatin1(kDefaultTheme);
    }
    if (m_theme == next) {
        return;
    }
    m_theme = next;
    QSettings settings(QSettings::UserScope,
                       QString::fromLatin1(kOrganization),
                       QString::fromLatin1(kApplication));
    settings.setValue(QString::fromLatin1(kThemeKey), m_theme);
    emit themeChanged();
}

void SettingsService::resetDefaults()
{
    setCxx2flowPath(QString::fromLatin1(kDefaultCxx2Flow));
    setDotPath(QString::fromLatin1(kDefaultDot));
    setTheme(QString::fromLatin1(kDefaultTheme));
}
