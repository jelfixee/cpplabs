#include <QApplication>
#include <QCoreApplication>
#include <QQmlApplicationEngine>
#include <QSettings>
#include <QStringList>
#include <QUrl>
#include <QtGlobal>

#include <QuickQanava>

int main(int argc, char *argv[])
{
    QCoreApplication::setOrganizationName(QStringLiteral("LabSuite"));
    QCoreApplication::setApplicationName(QStringLiteral("LabSuite"));
    QCoreApplication::setApplicationVersion(QStringLiteral("1.0.0"));

    QSettings settings;
    const QString theme = settings.value(QStringLiteral("ui/theme"), QStringLiteral("dark")).toString().toLower();
    const QByteArray materialTheme = theme == QStringLiteral("light") ? "Light" : "Dark";

    qputenv("QT_QUICK_CONTROLS_STYLE", "Material");
    qputenv("QT_QUICK_CONTROLS_MATERIAL_THEME", materialTheme);
    qputenv("QML_DISABLE_DISK_CACHE", "1");

    QApplication app(argc, argv);

    QQmlApplicationEngine engine;
    QuickQanava::initialize(&engine);

    QStringList importPaths;
    importPaths << QStringLiteral("qrc:/");
    importPaths << QStringLiteral("qrc:/qt/qml");
    importPaths << QCoreApplication::applicationDirPath();
    importPaths << QCoreApplication::applicationDirPath() + QStringLiteral("/QuickQanava/src");
    importPaths << QCoreApplication::applicationDirPath() + QStringLiteral("/modules");
    for (const QString &path : engine.importPathList()) {
        if (!importPaths.contains(path))
            importPaths << path;
    }
    engine.setImportPathList(importPaths);

    engine.loadFromModule("LabSuite", "Main");

    if (engine.rootObjects().isEmpty())
        return -1;

    return app.exec();
}
