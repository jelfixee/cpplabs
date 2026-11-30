#include "Lab2Algo.h"

#include <QVariantMap>

#include "core/parser/ParserService.h"

bool Lab2Algo::isInside(double x, double y)
{
    const bool inSquare = 0.0 <= x && x <= 1.0 && 0.0 <= y && y <= 1.0;
    const bool inQuarterDisk = x >= 0.0 && y <= 0.0 && x * x + y * y <= 1.0;
    return inSquare || inQuarterDisk;
}

QString Lab2Algo::defaultExpression()
{
    return QStringLiteral("(x >= 0 && x <= 1 && y >= 0 && y <= 1) || "
                          "(x >= 0 && y <= 0 && x^2 + y^2 <= 1)");
}

bool Lab2Algo::evaluateExpression(const QString &expression, double x, double y,
                                  bool &inside, QString &error)
{
    inside = false;
    if (expression.trimmed().isEmpty()) {
        error = QStringLiteral("Выражение области не может быть пустым");
        return false;
    }

    QVariantMap vars;
    vars.insert(QStringLiteral("x"), x);
    vars.insert(QStringLiteral("y"), y);

    // Парсер не потокобезопасен: расчёт контура выполняется в рабочем потоке,
    // поэтому у каждого потока должен быть свой экземпляр.
    thread_local ParserService parser;
    bool ok = false;
    const double value = parser.eval(expression, vars, ok, error);
    if (!ok) {
        return false;
    }
    inside = value != 0.0;
    return true;
}
