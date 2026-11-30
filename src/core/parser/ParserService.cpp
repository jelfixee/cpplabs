#include "ParserService.h"

#include <muParser.h>

#include <cmath>
#include <limits>

namespace {
constexpr double kPi = 3.14159265358979323846;
constexpr double kE = 2.71828182845904523536;
}

ParserService::ParserService(QObject *parent)
    : QObject(parent)
    , m_parser(std::make_unique<mu::Parser>())
{
    m_parser->DefineConst("pi", kPi);
    m_parser->DefineConst("e", kE);
}

ParserService::~ParserService() = default;

QVariantMap ParserService::evalExpression(const QString &expression, const QVariantMap &vars)
{
    bool ok = false;
    QString error;
    const double value = eval(expression, vars, ok, error);
    QVariantMap result;
    result.insert(QStringLiteral("ok"), ok);
    result.insert(QStringLiteral("value"), value);
    result.insert(QStringLiteral("error"), error);
    return result;
}

double ParserService::eval(const QString &expression, const QVariantMap &vars, bool &ok, QString &error)
{
    ok = false;
    error.clear();

    const QString trimmed = expression.trimmed();
    if (trimmed.isEmpty()) {
        error = QStringLiteral("Expression is empty");
        return std::numeric_limits<double>::quiet_NaN();
    }

    try {
        // Reset parser state for each evaluation.
        m_parser->ClearVar();
        m_parser->ClearConst();
        m_parser->DefineConst("pi", kPi);
        m_parser->DefineConst("e", kE);

        // muParser keeps pointers to variable storage; keep storage alive until Eval returns.
        std::vector<std::unique_ptr<double>> storage;
        storage.reserve(vars.size());
        for (auto it = vars.constBegin(); it != vars.constEnd(); ++it) {
            const QString name = it.key().trimmed();
            if (name.isEmpty()) {
                continue;
            }
            bool numberOk = false;
            const double value = it.value().toDouble(&numberOk);
            if (!numberOk) {
                error = QStringLiteral("Variable '%1' is not a number").arg(name);
                return std::numeric_limits<double>::quiet_NaN();
            }
            auto cell = std::make_unique<double>(value);
            m_parser->DefineVar(name.toStdString(), cell.get());
            storage.push_back(std::move(cell));
        }

        m_parser->SetExpr(trimmed.toStdString());
        const double result = m_parser->Eval();

        if (!std::isfinite(result)) {
            error = QStringLiteral("Result is not a finite number");
            return std::numeric_limits<double>::quiet_NaN();
        }

        ok = true;
        return result;
    } catch (mu::Parser::exception_type &e) {
        error = QString::fromStdString(e.GetMsg());
        return std::numeric_limits<double>::quiet_NaN();
    } catch (const std::exception &e) {
        error = QString::fromUtf8(e.what());
        return std::numeric_limits<double>::quiet_NaN();
    } catch (...) {
        error = QStringLiteral("Unknown parser error");
        return std::numeric_limits<double>::quiet_NaN();
    }
}
