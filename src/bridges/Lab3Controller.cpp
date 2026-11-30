#include "Lab3Controller.h"

#include <QPointF>
#include <QVariantMap>
#include <QVector>

#include "core/labs/lab3/NameAlgo.h"
#include "core/labs/lab3/PiecewiseAlgo.h"

Lab3Controller::Lab3Controller(QObject *parent)
    : QObject(parent)
    , m_expr1(PiecewiseAlgo::defaultFunctions().value(0))
    , m_expr2(PiecewiseAlgo::defaultFunctions().value(1))
    , m_expr3(PiecewiseAlgo::defaultFunctions().value(2))
    , m_fullName(QStringLiteral("Макаров Владислав Алексеевич"))
{
    computePiecewise();
    analyzeName();
}

QVariantList Lab3Controller::points1() const { return m_points1; }
QVariantList Lab3Controller::points2() const { return m_points2; }
QVariantList Lab3Controller::points3() const { return m_points3; }
QVariantList Lab3Controller::testPoints() const { return m_testPoints; }

QString Lab3Controller::expr1() const { return m_expr1; }
QString Lab3Controller::expr2() const { return m_expr2; }
QString Lab3Controller::expr3() const { return m_expr3; }
QString Lab3Controller::piecewiseError() const { return m_piecewiseError; }

QString Lab3Controller::fullName() const { return m_fullName; }
QString Lab3Controller::initials() const { return m_initials; }
QVariantList Lab3Controller::aIndexes() const { return m_aIndexes; }
QVariantList Lab3Controller::letter1Indexes() const { return m_letter1Indexes; }
QVariantList Lab3Controller::letter2Indexes() const { return m_letter2Indexes; }
QString Lab3Controller::searchLetter1() const { return m_searchLetter1; }
QString Lab3Controller::searchLetter2() const { return m_searchLetter2; }
bool Lab3Controller::hasYu() const { return m_hasYu; }
QString Lab3Controller::nameError() const { return m_nameError; }

void Lab3Controller::setFullName(const QString &value)
{
    if (m_fullName == value) {
        return;
    }
    m_fullName = value;
    emit fullNameChanged();
}

void Lab3Controller::setExpr1(const QString &value)
{
    if (m_expr1 == value) return;
    m_expr1 = value;
    emit expr1Changed();
}

void Lab3Controller::setExpr2(const QString &value)
{
    if (m_expr2 == value) return;
    m_expr2 = value;
    emit expr2Changed();
}

void Lab3Controller::setExpr3(const QString &value)
{
    if (m_expr3 == value) return;
    m_expr3 = value;
    emit expr3Changed();
}

void Lab3Controller::setSearchLetter1(const QString &value)
{
    if (m_searchLetter1 == value) return;
    m_searchLetter1 = value;
    emit searchLettersChanged();
}

void Lab3Controller::setSearchLetter2(const QString &value)
{
    if (m_searchLetter2 == value) return;
    m_searchLetter2 = value;
    emit searchLettersChanged();
}

QString Lab3Controller::validatePiecewiseExpression(const QString &value) const
{
    if (m_validator.validateNotEmpty(value).length() > 0) {
        return QStringLiteral("Функция не может быть пустой");
    }
    return m_validator.validateFunctionVariable(value, QStringLiteral("x"), 1.0);
}

void Lab3Controller::computePiecewise(int samples)
{
    const QStringList expressions = { m_expr1, m_expr2, m_expr3 };
    for (const QString &expr : expressions) {
        const QString error = validatePiecewiseExpression(expr);
        if (!error.isEmpty()) {
            setPiecewiseError(error);
            setPoints1({});
            setPoints2({});
            setPoints3({});
            return;
        }
    }

    QString sampleError;
    const QVector<QVector<QPointF>> segments =
        PiecewiseAlgo::sampleSegmentsWithFunctions(expressions, samples, &sampleError);
    if (!sampleError.isEmpty()) {
        setPiecewiseError(sampleError);
        setPoints1({});
        setPoints2({});
        setPoints3({});
        return;
    }

    setPiecewiseError({});
    setPoints1(segments.size() > 0 ? toVariantList(segments[0]) : QVariantList{});
    setPoints2(segments.size() > 1 ? toVariantList(segments[1]) : QVariantList{});
    setPoints3(segments.size() > 2 ? toVariantList(segments[2]) : QVariantList{});
    setTestPoints(PiecewiseAlgo::testPoints());
}

void Lab3Controller::analyzeName()
{
    const QString trimmed = m_fullName.trimmed();
    if (trimmed.isEmpty()) {
        setInitials({});
        setAIndexes({});
        setLetterIndexes({}, {});
        setHasYu(false);
        setNameError(QStringLiteral("Введите ФИО"));
        return;
    }

    const QVariantMap result = NameAlgo::analyzeWithLetters(trimmed, m_searchLetter1, m_searchLetter2);
    setInitials(result.value(QStringLiteral("initials")).toString());
    setAIndexes(result.value(QStringLiteral("aIndexes")).toList());
    setLetterIndexes(result.value(QStringLiteral("letter1Indexes")).toList(),
                     result.value(QStringLiteral("letter2Indexes")).toList());
    setHasYu(result.value(QStringLiteral("hasYu")).toBool());
    setNameError({});
}

QVariantList Lab3Controller::toVariantList(const QVector<QPointF> &points)
{
    QVariantList result;
    result.reserve(points.size());
    for (const QPointF &point : points) {
        result.append(QVariant::fromValue(point));
    }
    return result;
}

void Lab3Controller::setPoints1(const QVariantList &points)
{
    if (m_points1 == points) return;
    m_points1 = points;
    emit points1Changed();
}

void Lab3Controller::setPoints2(const QVariantList &points)
{
    if (m_points2 == points) return;
    m_points2 = points;
    emit points2Changed();
}

void Lab3Controller::setPoints3(const QVariantList &points)
{
    if (m_points3 == points) return;
    m_points3 = points;
    emit points3Changed();
}

void Lab3Controller::setTestPoints(const QVariantList &points)
{
    if (m_testPoints == points) return;
    m_testPoints = points;
    emit testPointsChanged();
}

void Lab3Controller::setPiecewiseError(const QString &value)
{
    if (m_piecewiseError == value) return;
    m_piecewiseError = value;
    emit piecewiseErrorChanged();
}

void Lab3Controller::setInitials(const QString &value)
{
    if (m_initials == value) return;
    m_initials = value;
    emit initialsChanged();
}

void Lab3Controller::setAIndexes(const QVariantList &value)
{
    if (m_aIndexes == value) return;
    m_aIndexes = value;
    emit aIndexesChanged();
}

void Lab3Controller::setLetterIndexes(const QVariantList &first, const QVariantList &second)
{
    if (m_letter1Indexes != first) {
        m_letter1Indexes = first;
        emit letterIndexesChanged();
    }
    if (m_letter2Indexes != second) {
        m_letter2Indexes = second;
        emit letterIndexesChanged();
    }
}

void Lab3Controller::setHasYu(bool value)
{
    if (m_hasYu == value) return;
    m_hasYu = value;
    emit hasYuChanged();
}

void Lab3Controller::setNameError(const QString &value)
{
    if (m_nameError == value) return;
    m_nameError = value;
    emit nameErrorChanged();
}
