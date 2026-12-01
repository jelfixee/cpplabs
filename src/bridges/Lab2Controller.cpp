#include "Lab2Controller.h"

#include <cmath>

#include <QVariantMap>
#include <QtConcurrent/QtConcurrentRun>

#include "core/labs/lab2/Lab2Algo.h"
#include "core/labs/lab2/RegionContourAlgo.h"

namespace {

QVariantMap point(double x, double y)
{
    QVariantMap result;
    result.insert(QStringLiteral("x"), x);
    result.insert(QStringLiteral("y"), y);
    return result;
}

QVariantList bandsToVariantList(const QVector<RegionBand> &bands)
{
    QVariantList result;
    result.reserve(bands.size());
    for (const RegionBand &band : bands) {
        QVariantList upper;
        QVariantList lower;
        upper.reserve(band.upper.size());
        lower.reserve(band.lower.size());
        for (const QPointF &p : band.upper) {
            upper.append(point(p.x(), p.y()));
        }
        for (const QPointF &p : band.lower) {
            lower.append(point(p.x(), p.y()));
        }
        if (upper.isEmpty() || lower.isEmpty()) {
            continue;
        }
        QVariantMap item;
        item.insert(QStringLiteral("upper"), QVariant::fromValue(upper));
        item.insert(QStringLiteral("lower"), QVariant::fromValue(lower));
        result.append(item);
    }
    return result;
}

// Вся тяжёлая работа — в worker-потоке: сканирование строк и бисекция границ.
RegionScanResult computeRegionContour(const RegionScanRequest &request)
{
    return RegionContourAlgo::scan(request);
}

} // namespace

Lab2Controller::Lab2Controller(QObject *parent)
    : QObject(parent)
    , m_resultText(QStringLiteral("Введите координаты и нажмите «Проверить»"))
{
    connect(&m_contourWatcher, &QFutureWatcher<RegionScanResult>::finished,
            this, &Lab2Controller::onContourReady);
    scheduleContourRebuild();
}

Lab2Controller::~Lab2Controller()
{
    m_contourWatcher.cancel();
    m_contourWatcher.waitForFinished();
}

double Lab2Controller::pointX() const { return m_pointX; }
double Lab2Controller::pointY() const { return m_pointY; }
bool Lab2Controller::inside() const { return m_inside; }
QVariantList Lab2Controller::regionContour() const { return m_regionContour; }
bool Lab2Controller::regionDashedBorder() const { return m_regionDashedBorder; }
QString Lab2Controller::regionExpression() const { return m_regionExpression; }
double Lab2Controller::regionXMin() const { return m_xMin; }
double Lab2Controller::regionXMax() const { return m_xMax; }
double Lab2Controller::regionYMin() const { return m_yMin; }
double Lab2Controller::regionYMax() const { return m_yMax; }
int Lab2Controller::regionScanRows() const { return m_scanRows; }
int Lab2Controller::regionScanColumns() const { return m_scanColumns; }
QString Lab2Controller::resultText() const { return m_resultText; }

void Lab2Controller::setPointX(double value)
{
    if (!std::isfinite(value) || m_pointX == value) {
        return;
    }
    m_pointX = value;
    emit pointXChanged();
}

void Lab2Controller::setPointY(double value)
{
    if (!std::isfinite(value) || m_pointY == value) {
        return;
    }
    m_pointY = value;
    emit pointYChanged();
}

void Lab2Controller::setRegionExpression(const QString &value)
{
    if (m_regionExpression == value) {
        return;
    }
    m_regionExpression = value;
    emit regionExpressionChanged();
    scheduleContourRebuild();
}

void Lab2Controller::setRegionXMin(double value)
{
    if (!std::isfinite(value) || m_xMin == value) {
        return;
    }
    m_xMin = value;
    emit regionRangeChanged();
    scheduleContourRebuild();
}

void Lab2Controller::setRegionXMax(double value)
{
    if (!std::isfinite(value) || m_xMax == value) {
        return;
    }
    m_xMax = value;
    emit regionRangeChanged();
    scheduleContourRebuild();
}

void Lab2Controller::setRegionYMin(double value)
{
    if (!std::isfinite(value) || m_yMin == value) {
        return;
    }
    m_yMin = value;
    emit regionRangeChanged();
    scheduleContourRebuild();
}

void Lab2Controller::setRegionYMax(double value)
{
    if (!std::isfinite(value) || m_yMax == value) {
        return;
    }
    m_yMax = value;
    emit regionRangeChanged();
    scheduleContourRebuild();
}

void Lab2Controller::setRegionScanRows(int value)
{
    if (value < 2 || m_scanRows == value) {
        return;
    }
    m_scanRows = value;
    emit regionScanChanged();
    scheduleContourRebuild();
}

void Lab2Controller::setRegionScanColumns(int value)
{
    if (value < 2 || m_scanColumns == value) {
        return;
    }
    m_scanColumns = value;
    emit regionScanChanged();
    scheduleContourRebuild();
}

RegionScanRequest Lab2Controller::currentRequest() const
{
    RegionScanRequest request;
    request.expression = m_regionExpression;
    request.xMin = m_xMin;
    request.xMax = m_xMax;
    request.yMin = m_yMin;
    request.yMax = m_yMax;
    request.rows = m_scanRows;
    request.columns = m_scanColumns;
    return request;
}

void Lab2Controller::scheduleContourRebuild()
{
    const RegionScanRequest request = currentRequest();
    if (request.xMin >= request.xMax || request.yMin >= request.yMax) {
        return;
    }
    if (m_contourRunning) {
        // Новый запрос будет запущен по завершении текущего (onContourReady).
        m_requested = request;
        return;
    }
    if (m_requested == request) {
        return;
    }
    m_requested = request;
    startContourComputation();
}

void Lab2Controller::startContourComputation()
{
    m_contourRunning = true;
    m_computing = m_requested;
    auto future = QtConcurrent::run(computeRegionContour, m_computing);
    m_contourWatcher.setFuture(future);
}

void Lab2Controller::onContourReady()
{
    m_contourRunning = false;
    const RegionScanRequest computed = m_computing;
    const RegionScanResult scanResult = m_contourWatcher.result();
    const QVariantList bands = bandsToVariantList(scanResult.bands);

    if (computed == currentRequest()) {
        setRegionContour(bands, scanResult.dashedBorder);
    } else {
        // Запрос за время расчёта изменился: m_requested уже содержит актуальный
        // снимок, поэтому запускаем его напрямую. Вызов scheduleContourRebuild()
        // здесь ничего не запустил бы из-за совпадения с m_requested.
        const RegionScanRequest latest = currentRequest();
        m_requested = latest;
        if (latest.xMin < latest.xMax && latest.yMin < latest.yMax) {
            startContourComputation();
        }
    }
}

void Lab2Controller::check()
{
    const QString xError = validateCoordinate(QString::number(m_pointX, 'g', 15));
    if (!xError.isEmpty()) {
        setResultText(QStringLiteral("Ошибка в x: %1").arg(xError));
        return;
    }
    const QString yError = validateCoordinate(QString::number(m_pointY, 'g', 15));
    if (!yError.isEmpty()) {
        setResultText(QStringLiteral("Ошибка в y: %1").arg(yError));
        return;
    }

    if (m_regionExpression.trimmed().isEmpty()) {
        setInside(Lab2Algo::isInside(m_pointX, m_pointY));
    } else {
        QString expressionError;
        if (!Lab2Algo::evaluateExpression(m_regionExpression, m_pointX, m_pointY,
                                          m_inside, expressionError)) {
            setResultText(QStringLiteral("Ошибка в выражении области: %1").arg(expressionError));
            return;
        }
        emit insideChanged();
    }
    setResultText(QStringLiteral("Точка (%1, %2) %3 области")
                      .arg(QString::number(m_pointX, 'g', 6),
                           QString::number(m_pointY, 'g', 6),
                           m_inside ? QStringLiteral("внутри") : QStringLiteral("снаружи")));
}

QString Lab2Controller::validateCoordinate(const QString &value) const
{
    const QString error = m_validator.validateNumber(value);
    if (error.isEmpty()) {
        return {};
    }
    return QStringLiteral("Введите конечное число");
}

QString Lab2Controller::validateRegionExpression(const QString &value) const
{
    const QString trimmed = value.trimmed();
    if (trimmed.isEmpty()) {
        return QStringLiteral("Выражение области не может быть пустым");
    }
    // Область задаётся выражением от двух переменных, поэтому обе переменные
    // должны быть определены одновременно (иначе muParser сообщит об
    // неопределённой переменной даже для корректного выражения).
    QVariantMap variables;
    variables.insert(QStringLiteral("x"), 0.5);
    variables.insert(QStringLiteral("y"), 0.5);
    const QString error = m_validator.validateExpressionVariables(trimmed, variables);
    if (!error.isEmpty()) {
        return error;
    }
    return {};
}

QVariantMap Lab2Controller::evaluateRegionExpression(double x, double y) const
{
    bool inside = false;
    QString error;
    const bool ok = Lab2Algo::evaluateExpression(m_regionExpression, x, y, inside, error);
    QVariantMap result;
    result.insert(QStringLiteral("ok"), ok);
    result.insert(QStringLiteral("inside"), inside);
    result.insert(QStringLiteral("error"), error);
    return result;
}

QString Lab2Controller::sourceCode() const
{
    return QStringLiteral(
        "#include <iostream>\n"
        "\n"
        "int main() {\n"
        "    double x, y;\n"
        "    std::cin >> x >> y;\n"
        "    if ((0 <= x && x <= 1 && 0 <= y && y <= 1) ||\n"
        "        (x * x + y * y <= 1 && x >= 0 && y <= 0)) {\n"
        "        std::cout << \"YES\" << std::endl;\n"
        "    } else {\n"
        "        std::cout << \"NO\" << std::endl;\n"
        "    }\n"
        "    return 0;\n"
        "}\n");
}

void Lab2Controller::setRegionContour(const QVariantList &bands, bool dashedBorder)
{
    if (m_regionContour == bands && m_regionDashedBorder == dashedBorder) {
        return;
    }
    m_regionContour = bands;
    m_regionDashedBorder = dashedBorder;
    emit regionContourChanged();
}

void Lab2Controller::setInside(bool value)
{
    if (m_inside == value) {
        return;
    }
    m_inside = value;
    emit insideChanged();
}

void Lab2Controller::setResultText(const QString &text)
{
    if (m_resultText == text) {
        return;
    }
    m_resultText = text;
    emit resultTextChanged();
}
