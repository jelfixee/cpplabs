#include "Cxx2FlowService.h"

#include <QColor>
#include <QDir>
#include <QFile>
#include <QFileInfo>
#include <QImage>
#include <QPainter>
#include <QPen>
#include <QPolygonF>
#include <QRect>
#include <QSettings>
#include <QTemporaryDir>
#include <QUrl>

namespace {
constexpr char kOrganization[] = "LabSuite";
constexpr char kApplication[] = "LabSuite";
}

Cxx2FlowService::Cxx2FlowService(QObject *parent)
    : QObject(parent)
    , m_process(new QProcess(this))
    , m_tempDir(std::make_unique<QTemporaryDir>())
{
    connect(m_process, &QProcess::finished, this, &Cxx2FlowService::onProcessFinished);
    connect(m_process, &QProcess::errorOccurred, this, &Cxx2FlowService::onProcessError);
}

Cxx2FlowService::~Cxx2FlowService() = default;

QString Cxx2FlowService::svgPath() const
{
    return m_svgPath;
}

QString Cxx2FlowService::pngPath() const
{
    return m_pngPath;
}

bool Cxx2FlowService::busy() const
{
    return m_busy;
}

QString Cxx2FlowService::error() const
{
    return m_error;
}

void Cxx2FlowService::renderCode(QString cppCode)
{
    if (m_busy) {
        m_process->kill();
        m_process->waitForFinished(1000);
    }

    if (!m_tempDir || !m_tempDir->isValid()) {
        m_tempDir = std::make_unique<QTemporaryDir>();
    }
    if (!m_tempDir->isValid()) {
        setSvgPath({});
        setError(QStringLiteral("Не удалось создать временную директорию"));
        setBusy(false);
        return;
    }

    const QDir workDir(m_tempDir->path());
    m_sourcePath = workDir.filePath(QStringLiteral("flow.cpp"));
    m_dotPath = workDir.filePath(QStringLiteral("flow.dot"));
    m_svgFilePath = workDir.filePath(QStringLiteral("flow.svg"));
    m_pngFilePath = workDir.filePath(QStringLiteral("flow.png"));

    QFile::remove(m_dotPath);
    QFile::remove(m_svgFilePath);
    QFile::remove(m_pngFilePath);
    setSvgPath({});
    setPngPath({});

    QFile source(m_sourcePath);
    if (!source.open(QIODevice::WriteOnly | QIODevice::Truncate)) {
        setError(QStringLiteral("Не удалось записать временный C++-файл"));
        setBusy(false);
        return;
    }
    source.write(cppCode.toUtf8());
    source.close();

    setError({});
    setBusy(true);
    m_stage = Stage::Cxx2Flow;
    startStage(toolPath(QStringLiteral("cxx2flow/path"), QStringLiteral("cxx2flow")),
               QStringList{m_sourcePath, QStringLiteral("-o"), m_dotPath});
}

void Cxx2FlowService::startStage(const QString &program, const QStringList &arguments)
{
    if (program.trimmed().isEmpty()) {
        onProcessError(QProcess::FailedToStart);
        return;
    }
    m_process->start(program, arguments);
}

void Cxx2FlowService::onProcessFinished(int exitCode, QProcess::ExitStatus status)
{
    if (status != QProcess::NormalExit || exitCode != 0) {
        const QString details = QString::fromLocal8Bit(m_process->readAllStandardError()).trimmed();
        const QString stageName = m_stage == Stage::Cxx2Flow
                                      ? QStringLiteral("cxx2flow")
                                      : QStringLiteral("dot");
        setError(QStringLiteral("%1 завершился с ошибкой (%2): %3")
                     .arg(stageName, QString::number(exitCode), details));
        setSvgPath({});
        setBusy(false);
        return;
    }

    if (m_stage == Stage::Cxx2Flow) {
        if (!QFileInfo::exists(m_dotPath) || QFileInfo(m_dotPath).size() == 0) {
            setError(QStringLiteral("cxx2flow не создал DOT-файл"));
            setBusy(false);
            return;
        }
        m_stage = Stage::Dot;
        // PNG дублирует SVG: в некоторых сборках Qt нет плагина qsvgimageplugin.
        startStage(toolPath(QStringLiteral("graphviz/dot"), QStringLiteral("dot")),
                   QStringList{QStringLiteral("-Tsvg"), QStringLiteral("-o"), m_svgFilePath,
                               QStringLiteral("-Tpng"), QStringLiteral("-o"), m_pngFilePath,
                               m_dotPath});
        return;
    }

    if (!QFileInfo::exists(m_svgFilePath) || QFileInfo(m_svgFilePath).size() == 0) {
        setError(QStringLiteral("Graphviz не создал SVG-файл"));
        setBusy(false);
        return;
    }
    setError({});
    setSvgPath(QUrl::fromLocalFile(m_svgFilePath).toString());
    if (QFileInfo::exists(m_pngFilePath)) {
        setPngPath(QUrl::fromLocalFile(m_pngFilePath).toString());
    }
    setBusy(false);
}

void Cxx2FlowService::onProcessError(QProcess::ProcessError processError)
{
    if (processError != QProcess::FailedToStart) {
        return;
    }

    if (m_stage == Stage::Cxx2Flow) {
        writeFallbackSvg();
        writeFallbackPng();
        setError(QStringLiteral("cxx2flow недоступен — показана упрощённая блок-схема"));
    } else {
        setError(QStringLiteral("Graphviz (dot) недоступен — не удалось построить блок-схему"));
        setSvgPath({});
        setPngPath({});
    }
    setBusy(false);
}

QString Cxx2FlowService::toolPath(const QString &key, const QString &defaultName) const
{
    const QSettings settings(QSettings::UserScope,
                             QString::fromLatin1(kOrganization),
                             QString::fromLatin1(kApplication));
    return settings.value(key, defaultName).toString();
}

void Cxx2FlowService::writeFallbackSvg()
{
    QFile file(m_svgFilePath);
    if (!file.open(QIODevice::WriteOnly | QIODevice::Truncate)) {
        setSvgPath({});
        return;
    }

    const QByteArray svg = R"svg(<svg xmlns="http://www.w3.org/2000/svg" width="520" height="400" viewBox="0 0 520 400">
  <rect width="520" height="400" fill="#27292e"/>
  <g font-family="sans-serif" font-size="14" fill="#e0e0e0" text-anchor="middle">
    <rect x="190" y="16" width="140" height="36" rx="6" fill="#3a3d44" stroke="#4fc3f7"/>
    <text x="260" y="39">START</text>
    <path d="M260 52 L260 76" stroke="#4fc3f7" fill="none"/>
    <rect x="180" y="76" width="160" height="36" rx="6" fill="#3a3d44" stroke="#4fc3f7"/>
    <text x="260" y="99">input x, y</text>
    <path d="M260 112 L260 136" stroke="#4fc3f7" fill="none"/>
    <polygon points="260,136 400,178 260,220 120,178" fill="#3a3d44" stroke="#4fc3f7"/>
    <text x="260" y="170">0&lt;=x&lt;=1, 0&lt;=y&lt;=1</text>
    <text x="260" y="190">или x^2+y^2&lt;=1, x&gt;=0, y&lt;=0</text>
    <path d="M400 178 L455 178 L455 250" stroke="#4fc3f7" fill="none"/>
    <text x="430" y="172" fill="#81c784">YES</text>
    <path d="M120 178 L65 178 L65 250" stroke="#4fc3f7" fill="none"/>
    <text x="90" y="172" fill="#e57373">NO</text>
    <rect x="385" y="250" width="105" height="36" rx="6" fill="#3a3d44" stroke="#81c784"/>
    <text x="437" y="273">YES</text>
    <rect x="30" y="250" width="100" height="36" rx="6" fill="#3a3d44" stroke="#e57373"/>
    <text x="80" y="273">NO</text>
    <text x="260" y="345" font-size="12" fill="#9e9e9e">cxx2flow недоступен — упрощённая блок-схема</text>
    <text x="260" y="368" font-size="12" fill="#9e9e9e">настройте путь в QSettings: cxx2flow/path</text>
  </g>
</svg>
)svg";
    file.write(svg);
    file.close();
    setSvgPath(QUrl::fromLocalFile(m_svgFilePath).toString());
}

void Cxx2FlowService::writeFallbackPng()
{
    QImage image(520, 400, QImage::Format_RGB32);
    image.fill(QColor(QStringLiteral("#27292e")));

    QPainter painter(&image);
    painter.setRenderHint(QPainter::Antialiasing);
    QPen pen(QColor(QStringLiteral("#4fc3f7")));
    pen.setWidth(2);
    painter.setPen(pen);
    painter.setBrush(QColor(QStringLiteral("#3a3d44")));

    painter.drawRect(QRect(190, 16, 140, 36));
    painter.drawRect(QRect(180, 76, 160, 36));
    painter.drawPolygon(QPolygonF({QPointF(260, 136), QPointF(400, 178),
                                   QPointF(260, 220), QPointF(120, 178)}));
    painter.drawRect(QRect(385, 250, 105, 36));
    painter.drawRect(QRect(30, 250, 100, 36));
    painter.drawLine(260, 52, 260, 76);
    painter.drawLine(260, 112, 260, 136);
    painter.drawLine(400, 178, 455, 178);
    painter.drawLine(455, 178, 455, 250);
    painter.drawLine(120, 178, 65, 178);
    painter.drawLine(65, 178, 65, 250);

    painter.setPen(QColor(QStringLiteral("#e0e0e0")));
    painter.drawText(QRect(190, 16, 140, 36), Qt::AlignCenter, QStringLiteral("START"));
    painter.drawText(QRect(180, 76, 160, 36), Qt::AlignCenter, QStringLiteral("input x, y"));
    painter.drawText(QRect(130, 155, 260, 48), Qt::AlignCenter,
                     QStringLiteral("0<=x<=1, 0<=y<=1\nor x^2+y^2<=1, x>=0, y<=0"));
    painter.drawText(QRect(385, 250, 105, 36), Qt::AlignCenter, QStringLiteral("YES"));
    painter.drawText(QRect(30, 250, 100, 36), Qt::AlignCenter, QStringLiteral("NO"));
    painter.setPen(QColor(QStringLiteral("#9e9e9e")));
    painter.drawText(QRect(0, 340, 520, 40), Qt::AlignCenter,
                     QStringLiteral("cxx2flow unavailable - simplified flowchart"));
    painter.end();

    if (image.save(m_pngFilePath)) {
        setPngPath(QUrl::fromLocalFile(m_pngFilePath).toString());
    }
}

void Cxx2FlowService::setBusy(bool value)
{
    if (m_busy == value) {
        return;
    }
    m_busy = value;
    emit busyChanged();
}

void Cxx2FlowService::setError(const QString &text)
{
    if (m_error == text) {
        return;
    }
    m_error = text;
    emit errorChanged();
}

void Cxx2FlowService::setSvgPath(const QString &path)
{
    if (m_svgPath == path) {
        return;
    }
    m_svgPath = path;
    emit svgPathChanged();
}

void Cxx2FlowService::setPngPath(const QString &path)
{
    if (m_pngPath == path) {
        return;
    }
    m_pngPath = path;
    emit pngPathChanged();
}
