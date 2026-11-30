#include "Lab3Controller.h"

#include <QPointF>
#include <QVariantMap>
#include <QVector>

#include "core/labs/lab3/NameAlgo.h"
#include "core/labs/lab3/PiecewiseAlgo.h"

Lab3Controller::Lab3Controller(QObject *parent)
    : QObject(parent)
    , m_fullName(QStringLiteral("Макаров Владислав Алексеевич"))
{
    computePiecewise();
    analyzeName();
}

QVariantList Lab3Controller::points1() const { return m_points1; }
QVariantList Lab3Controller::points2() const { return m_points2; }
QVariantList Lab3Controller::points3() const { return m_points3; }
QVariantList Lab3Controller::testPoints() const { return m_testPoints; }

QString Lab3Controller::fullName() const { return m_fullName; }
QString Lab3Controller::initials() const { return m_initials; }
QVariantList Lab3Controller::aIndexes() const { return m_aIndexes; }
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

void Lab3Controller::computePiecewise(int samples)
{
    const QVector<QVector<QPointF>> segments = PiecewiseAlgo::sampleSegments(samples);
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
        setHasYu(false);
        setNameError(QStringLiteral("Введите ФИО"));
        return;
    }

    const QVariantMap result = NameAlgo::analyze(trimmed);
    setInitials(result.value(QStringLiteral("initials")).toString());
    setAIndexes(result.value(QStringLiteral("aIndexes")).toList());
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
