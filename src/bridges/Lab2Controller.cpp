#include "Lab2Controller.h"

#include <cmath>
#include <limits>

#include <QVariantList>
#include <QVariantMap>
#include <QtConcurrent/QtConcurrentRun>

#include "core/labs/lab2/Lab2Algo.h"

namespace {
constexpr double kPi = 3.14159265358979323846;
constexpr int kArcSegments = 80;

// Область задаётся на координатах графика [-1.5, 1.5].
constexpr double kViewMin = -1.5;
constexpr double kViewMax = 1.5;
constexpr int kContourXSamples = 121;
constexpr int kContourYSamples = 121;

QVariantList computeRegionContour(const QString &expression)
{
    QVariantList contour;
    if (expression.trimmed().isEmpty()) {
        return contour;
    }

    const double nan = std::numeric_limits<double>::quiet_NaN();
    const double xStep = (kViewMax - kViewMin) / static_cast<double>(kContourXSamples - 1);
    const double yStep = (kViewMax - kViewMin) / static_cast<double>(kContourYSamples - 1);
    contour.reserve(kContourXSamples);

    for (int ix = 0; ix < kContourXSamples; ++ix) {
        const double x = kViewMin + xStep * ix;
        double lower = nan;
        double upper = nan;
        for (int iy = 0; iy < kContourYSamples; ++iy) {
            const double y = kViewMin + yStep * iy;
            bool inside = false;
            QString error;
            if (Lab2Algo::evaluateExpression(expression, x, y, inside, error) && inside) {
                if (std::isnan(lower)) {
                    lower = y;
                }
                upper = y;
            }
        }

        QVariantMap point;
        point.insert(QStringLiteral("x"), x);
        point.insert(QStringLiteral("yLower"), lower);
        point.insert(QStringLiteral("yUpper"), upper);
        contour.append(point);
    }
    return contour;
}

} // namespace

Lab2Controller::Lab2Controller(QObject *parent)
    : QObject(parent)
    , m_regionPoints(buildRegionPoints())
    , m_resultText(QStringLiteral("Введите координаты и нажмите «Проверить»"))
{
    connect(&m_contourWatcher, &QFutureWatcher<QVariantList>::finished,
            this, &Lab2Controller::onContourReady);
    // Первый (и единственный при неизменном выражении) расчёт контура.
    scheduleContourRebuild();
}

Lab2Controller::~Lab2Controller()
{
    m_contourWatcher.cancel();
    m_contourWatcher.waitForFinished();
}

double Lab2Controller::pointX() const
{
    return m_pointX;
}

double Lab2Controller::pointY() const
{
    return m_pointY;
}

bool Lab2Controller::inside() const
{
    return m_inside;
}

QVariantList Lab2Controller::regionPoints() const
{
    return m_regionPoints;
}

QVariantList Lab2Controller::regionContour() const
{
    return m_regionContour;
}

QString Lab2Controller::regionExpression() const
{
    return m_regionExpression;
}

QString Lab2Controller::resultText() const
{
    return m_resultText;
}

void Lab2Controller::setPointX(double value)
{
    if (m_pointX == value) {
        return;
    }
    m_pointX = value;
    emit pointXChanged();
}

void Lab2Controller::setPointY(double value)
{
    if (m_pointY == value) {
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
    // Пересчёт контура запускается только при реальном изменении выражения;
    // изменение размера окна сюда никогда не попадает.
    scheduleContourRebuild();
}

void Lab2Controller::scheduleContourRebuild()
{
    if (m_regionExpression == m_contourExpression) {
        return;
    }
    m_contourExpression = m_regionExpression;
    if (m_contourRunning) {
        // Новый запрос будет обработан по завершении текущего (см. onContourReady).
        return;
    }

    m_contourRunning = true;
    m_computingExpression = m_contourExpression;
    auto future = QtConcurrent::run(computeRegionContour, m_computingExpression);
    m_contourWatcher.setFuture(future);
}

void Lab2Controller::onContourReady()
{
    m_contourRunning = false;
    const QString computedExpression = m_computingExpression;
    const QVariantList points = m_contourWatcher.result();

    // Не применять устаревший результат, если пока считался контур пользователь
    // успел изменить выражение.
    if (computedExpression == m_regionExpression) {
        setRegionContour(points);
    }
    if (m_contourExpression != computedExpression) {
        scheduleContourRebuild();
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

QVariantList Lab2Controller::buildRegionPoints()
{
    // Для каждого x из [0, 1] область ограничена снизу четвертью окружности,
    // сверху — прямой y = 1. Эти точки сразу годятся для двух серий AreaSeries.
    QVariantList points;
    points.reserve(kArcSegments + 1);
    for (int i = 0; i <= kArcSegments; ++i) {
        double x = 0.0;
        double lower = -1.0;
        if (i == kArcSegments) {
            x = 1.0;
            lower = 0.0;
        } else if (i > 0) {
            const double angle = -kPi / 2.0 + (kPi / 2.0) * i / kArcSegments;
            x = std::cos(angle);
            lower = std::sin(angle);
        }

        QVariantMap point;
        point.insert(QStringLiteral("x"), x);
        point.insert(QStringLiteral("y"), lower);
        point.insert(QStringLiteral("yLower"), lower);
        point.insert(QStringLiteral("yUpper"), 1.0);
        points.append(point);
    }
    return points;
}

void Lab2Controller::setRegionContour(const QVariantList &points)
{
    if (m_regionContour == points) {
        return;
    }
    m_regionContour = points;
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
