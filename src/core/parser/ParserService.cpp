#include "ParserService.h"

#include <muParser.h>

#include <cmath>
#include <limits>

namespace {
constexpr double kPi = 3.14159265358979323846;
constexpr double kE = 2.71828182845904523536;

double logicalAnd(double left, double right)
{
    return (left != 0.0 && right != 0.0) ? 1.0 : 0.0;
}

double logicalOr(double left, double right)
{
    return (left != 0.0 || right != 0.0) ? 1.0 : 0.0;
}

double logicalNot(double value)
{
    return value == 0.0 ? 1.0 : 0.0;
}

// muParser reserves "&&" and "||" for its built-in token table even though the
// shipped bytecode does not register those operators. Use the free single
// character tokens instead and normalise user input before parsing.
QString normalizeLogicalOperators(const QString &expression)
{
    QString result;
    result.reserve(expression.size());
    for (int i = 0; i < expression.size(); ++i) {
        const QChar ch = expression.at(i);
        if (ch == QChar(u'&') && i + 1 < expression.size() && expression.at(i + 1) == QChar(u'&')) {
            result.append(QChar(u'&'));
            ++i;
        } else if (ch == QChar(u'|') && i + 1 < expression.size() && expression.at(i + 1) == QChar(u'|')) {
            result.append(QChar(u'|'));
            ++i;
        } else {
            result.append(ch);
        }
    }
    return result;
}
} // namespace

ParserService::ParserService(QObject *parent)
    : QObject(parent)
    , m_parser(std::make_unique<mu::Parser>())
{
    m_parser->DefineConst("pi", kPi);
    m_parser->DefineConst("e", kE);
    m_parser->DefineOprt("|", logicalOr, 1, mu::oaLEFT);
    m_parser->DefineOprt("&", logicalAnd, 2, mu::oaLEFT);
    m_parser->DefineInfixOprt("!", logicalNot, 7);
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

    const QString trimmed = normalizeLogicalOperators(expression.trimmed());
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
