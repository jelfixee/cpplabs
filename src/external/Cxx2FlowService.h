#pragma once

#include <QObject>
#include <QProcess>
#include <QString>
#include <QStringList>
#include <QtQml/qqmlregistration.h>

#include <memory>

class QTemporaryDir;

class Cxx2FlowService : public QObject
{
    Q_OBJECT
    QML_ELEMENT

public:
    explicit Cxx2FlowService(QObject *parent = nullptr);
    ~Cxx2FlowService() override;

    Q_PROPERTY(QString svgPath READ svgPath NOTIFY svgPathChanged)
    Q_PROPERTY(QString pngPath READ pngPath NOTIFY pngPathChanged)
    Q_PROPERTY(bool busy READ busy NOTIFY busyChanged)
    Q_PROPERTY(QString error READ error NOTIFY errorChanged)

    QString svgPath() const;
    QString pngPath() const;
    bool busy() const;
    QString error() const;

    Q_INVOKABLE void renderCode(QString cppCode);

signals:
    void svgPathChanged();
    void pngPathChanged();
    void busyChanged();
    void errorChanged();

private slots:
    void onProcessFinished(int exitCode, QProcess::ExitStatus status);
    void onProcessError(QProcess::ProcessError error);

private:
    enum class Stage { Cxx2Flow, Dot };

    void startStage(const QString &program, const QStringList &arguments);
    void setBusy(bool value);
    void setError(const QString &text);
    void setSvgPath(const QString &path);
    void setPngPath(const QString &path);
    QString toolPath(const QString &key, const QString &defaultName) const;
    void writeFallbackSvg();
    void writeFallbackPng();

    QProcess *m_process = nullptr;
    std::unique_ptr<QTemporaryDir> m_tempDir;
    QString m_sourcePath;
    QString m_dotPath;
    QString m_svgFilePath;
    QString m_pngFilePath;
    QString m_svgPath;
    QString m_pngPath;
    QString m_error;
    Stage m_stage = Stage::Cxx2Flow;
    bool m_busy = false;
};
