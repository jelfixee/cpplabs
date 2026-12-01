#include "Lab3Controller.h"

#include <QHash>
#include <QPointF>
#include <QVariantMap>
#include <QVector>

#include "core/labs/lab3/NameAlgo.h"
#include "core/labs/lab3/PiecewiseAlgo.h"

PiecewiseTableModel::PiecewiseTableModel(QObject *parent)
    : QAbstractTableModel(parent)
{
}

int PiecewiseTableModel::rowCount(const QModelIndex &parent) const
{
    return parent.isValid() ? 0 : m_rows.size();
}

int PiecewiseTableModel::columnCount(const QModelIndex &parent) const
{
    return parent.isValid() ? 0 : 3;
}

QVariant PiecewiseTableModel::data(const QModelIndex &index, int role) const
{
    if (!index.isValid() || index.row() >= m_rows.size() || index.column() < 0
        || index.column() >= columnCount()) {
        return {};
    }

    const PiecewiseTableRow &row = m_rows.at(index.row());
    switch (role) {
    case Qt::DisplayRole:
        switch (index.column()) {
        case 0: return QString::number(row.x, 'g', 8);
        case 1: return row.defined ? QString::number(row.y, 'g', 8) : QStringLiteral("—");
        case 2: return row.note;
        default: return {};
        }
    case KindRole: return row.kind;
    case NoteRole: return row.note;
    case XRole: return row.x;
    case YRole: return row.defined ? QVariant(row.y) : QVariant();
    default: return {};
    }
}

QVariant PiecewiseTableModel::headerData(int section, Qt::Orientation orientation, int role) const
{
    if (role != Qt::DisplayRole || orientation != Qt::Horizontal) {
        return QAbstractTableModel::headerData(section, orientation, role);
    }
    switch (section) {
    case 0: return QStringLiteral("x");
    case 1: return QStringLiteral("f(x)");
    case 2: return QStringLiteral("Примечание");
    default: return {};
    }
}

QHash<int, QByteArray> PiecewiseTableModel::roleNames() const
{
    QHash<int, QByteArray> roles = QAbstractTableModel::roleNames();
    roles[KindRole] = "rowKind";
    roles[NoteRole] = "note";
    roles[XRole] = "xValue";
    roles[YRole] = "yValue";
    return roles;
}

void PiecewiseTableModel::setRows(const QVector<PiecewiseTableRow> &rows)
{
    if (m_rows.size() == rows.size()) {
        bool same = true;
        for (int i = 0; i < rows.size(); ++i) {
            if (m_rows[i].x != rows[i].x || m_rows[i].y != rows[i].y
                || m_rows[i].defined != rows[i].defined || m_rows[i].kind != rows[i].kind
                || m_rows[i].note != rows[i].note) {
                same = false;
                break;
            }
        }
        if (same) {
            return;
        }
    }
    beginResetModel();
    m_rows = rows;
    endResetModel();
}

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
QAbstractItemModel *Lab3Controller::tableModel() { return &m_tableModel; }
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

QStringList Lab3Controller::defaultBoundaryTexts() const
{
    return PiecewiseAlgo::boundaryTexts(PiecewiseAlgo::defaultRanges());
}

QString Lab3Controller::validatePiecewiseExpression(const QString &value) const
{
    if (!m_validator.validateNotEmpty(value).isEmpty()) {
        return QStringLiteral("Функция не может быть пустой");
    }
    return m_validator.validateFunctionVariable(value, QStringLiteral("x"), 1.0);
}

QString Lab3Controller::validateBoundary(const QString &value) const
{
    if (!m_validator.validateNumber(value).isEmpty()) {
        return QStringLiteral("Введите конечное число");
    }
    return {};
}

QString Lab3Controller::validateSamples(const QString &value) const
{
    bool ok = false;
    const int samples = value.trimmed().toInt(&ok);
    if (!ok || samples < 2 || samples > 10000) {
        return QStringLiteral("Число точек: от 2 до 10000");
    }
    return {};
}

void Lab3Controller::computePiecewise(int samples)
{
    const QStringList boundaries = PiecewiseAlgo::boundaryTexts(PiecewiseAlgo::defaultRanges());
    QVariantList values;
    for (const QString &text : boundaries) {
        values.append(text);
    }
    computePiecewiseWithRanges(samples, values);
}

void Lab3Controller::computePiecewiseWithRanges(int samples, const QVariantList &boundaries)
{
    const QStringList expressions = { m_expr1, m_expr2, m_expr3 };
    for (const QString &expr : expressions) {
        const QString error = validatePiecewiseExpression(expr);
        if (!error.isEmpty()) {
            setPiecewiseError(error);
            clearPiecewise();
            return;
        }
    }
    if (boundaries.size() != 6) {
        setPiecewiseError(QStringLiteral("Нужно задать границы трёх отрезков"));
        clearPiecewise();
        return;
    }

    QVector<PiecewiseRange> ranges;
    ranges.reserve(3);
    for (int i = 0; i < 3; ++i) {
        const QString leftText = boundaries.at(i * 2).toString();
        const QString rightText = boundaries.at(i * 2 + 1).toString();
        const QString leftError = validateBoundary(leftText);
        const QString rightError = validateBoundary(rightText);
        if (!leftError.isEmpty() || !rightError.isEmpty()) {
            setPiecewiseError(QStringLiteral("Участок %1: некорректная граница").arg(i + 1));
            clearPiecewise();
            return;
        }
        ranges.append({ leftText.trimmed().toDouble(), rightText.trimmed().toDouble() });
    }
    for (int i = 0; i < ranges.size(); ++i) {
        if (ranges[i].left >= ranges[i].right) {
            setPiecewiseError(QStringLiteral("Участок %1: левая граница должна быть меньше правой").arg(i + 1));
            clearPiecewise();
            return;
        }
        if (i > 0 && ranges[i].left < ranges[i - 1].right - 1e-9) {
            setPiecewiseError(QStringLiteral("Отрезки не должны пересекаться"));
            clearPiecewise();
            return;
        }
    }

    const PiecewiseEvaluation evaluation = PiecewiseAlgo::evaluate(expressions, ranges, samples);
    if (!evaluation.error.isEmpty()) {
        setPiecewiseError(evaluation.error);
        clearPiecewise();
        return;
    }

    setPiecewiseError({});
    applyEvaluation(evaluation);
}

void Lab3Controller::applyEvaluation(const PiecewiseEvaluation &evaluation)
{
    setPoints1(evaluation.segments.size() > 0 ? toVariantList(evaluation.segments[0]) : QVariantList{});
    setPoints2(evaluation.segments.size() > 1 ? toVariantList(evaluation.segments[1]) : QVariantList{});
    setPoints3(evaluation.segments.size() > 2 ? toVariantList(evaluation.segments[2]) : QVariantList{});
    setTestPoints(rowsToVariantList(evaluation.rows));
    m_tableModel.setRows(evaluation.rows);
}

void Lab3Controller::clearPiecewise()
{
    setPoints1({});
    setPoints2({});
    setPoints3({});
    setTestPoints({});
    m_tableModel.setRows({});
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

QVariantList Lab3Controller::rowsToVariantList(const QVector<PiecewiseTableRow> &rows)
{
    QVariantList result;
    result.reserve(rows.size());
    for (const PiecewiseTableRow &row : rows) {
        QVariantMap item;
        item.insert(QStringLiteral("x"), row.x);
        item.insert(QStringLiteral("y"), row.defined ? QVariant(row.y) : QVariant());
        item.insert(QStringLiteral("yText"), row.defined
                        ? QString::number(row.y, 'g', 8)
                        : QStringLiteral("не определено"));
        item.insert(QStringLiteral("kind"), row.kind);
        item.insert(QStringLiteral("note"), row.note);
        result.append(item);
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
    if (m_aIndexes != value) {
        m_aIndexes = value;
        emit aIndexesChanged();
    }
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
