#include "Lab2Controller.h"

#include <cmath>
#include <QVariantMap>

#include "core/labs/lab2/Lab2Algo.h"

namespace {
constexpr double kPi = 3.14159265358979323846;
constexpr int kArcSegments = 80;
}

Lab2Controller::Lab2Controller(QObject *parent)
    : QObject(parent)
    , m_regionPoints(buildRegionPoints())
    , m_resultText(QStringLiteral("Введите координаты и нажмите «Проверить»"))
{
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

    setInside(Lab2Algo::isInside(m_pointX, m_pointY));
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
