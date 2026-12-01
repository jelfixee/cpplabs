#pragma once

#include <QAbstractItemModel>
#include <QAbstractTableModel>
#include <QObject>
#include <QString>
#include <QStringList>
#include <QVariantList>
#include <QtQml/qqmlregistration.h>

#include <array>

#include "core/labs/lab3/PiecewiseAlgo.h"
#include "core/validation/ValidatorService.h"

// Модель таблицы значений: TableView виртуализирует строки, поэтому 100+
// точек не создают сотни QML-элементов.
class PiecewiseTableModel : public QAbstractTableModel
{
public:
    explicit PiecewiseTableModel(QObject *parent = nullptr);

    enum Role {
        KindRole = Qt::UserRole + 1,
        NoteRole,
        XRole,
        YRole
    };

    int rowCount(const QModelIndex &parent = QModelIndex()) const override;
    int columnCount(const QModelIndex &parent = QModelIndex()) const override;
    QVariant data(const QModelIndex &index, int role = Qt::DisplayRole) const override;
    QVariant headerData(int section, Qt::Orientation orientation,
                        int role = Qt::DisplayRole) const override;
    QHash<int, QByteArray> roleNames() const override;

    void setRows(const QVector<PiecewiseTableRow> &rows);

private:
    QVector<PiecewiseTableRow> m_rows;
};

class Lab3Controller : public QObject
{
    Q_OBJECT
    QML_ELEMENT

public:
    explicit Lab3Controller(QObject *parent = nullptr);

    Q_PROPERTY(QVariantList points1 READ points1 NOTIFY points1Changed)
    Q_PROPERTY(QVariantList points2 READ points2 NOTIFY points2Changed)
    Q_PROPERTY(QVariantList points3 READ points3 NOTIFY points3Changed)
    Q_PROPERTY(QVariantList testPoints READ testPoints NOTIFY testPointsChanged)
    Q_PROPERTY(QAbstractItemModel *tableModel READ tableModel CONSTANT)
    Q_PROPERTY(QString expr1 READ expr1 WRITE setExpr1 NOTIFY expr1Changed)
    Q_PROPERTY(QString expr2 READ expr2 WRITE setExpr2 NOTIFY expr2Changed)
    Q_PROPERTY(QString expr3 READ expr3 WRITE setExpr3 NOTIFY expr3Changed)
    Q_PROPERTY(QString piecewiseError READ piecewiseError NOTIFY piecewiseErrorChanged)

    Q_PROPERTY(QString fullName READ fullName WRITE setFullName NOTIFY fullNameChanged)
    Q_PROPERTY(QString initials READ initials NOTIFY initialsChanged)
    Q_PROPERTY(QVariantList aIndexes READ aIndexes NOTIFY aIndexesChanged)
    Q_PROPERTY(QVariantList letter1Indexes READ letter1Indexes NOTIFY letterIndexesChanged)
    Q_PROPERTY(QVariantList letter2Indexes READ letter2Indexes NOTIFY letterIndexesChanged)
    Q_PROPERTY(QString searchLetter1 READ searchLetter1 WRITE setSearchLetter1 NOTIFY searchLettersChanged)
    Q_PROPERTY(QString searchLetter2 READ searchLetter2 WRITE setSearchLetter2 NOTIFY searchLettersChanged)
    Q_PROPERTY(bool hasYu READ hasYu NOTIFY hasYuChanged)
    Q_PROPERTY(QString nameError READ nameError NOTIFY nameErrorChanged)

    QVariantList points1() const;
    QVariantList points2() const;
    QVariantList points3() const;
    QVariantList testPoints() const;
    QAbstractItemModel *tableModel();
    QString expr1() const;
    QString expr2() const;
    QString expr3() const;
    QString piecewiseError() const;

    QString fullName() const;
    QString initials() const;
    QVariantList aIndexes() const;
    QVariantList letter1Indexes() const;
    QVariantList letter2Indexes() const;
    QString searchLetter1() const;
    QString searchLetter2() const;
    bool hasYu() const;
    QString nameError() const;

    void setFullName(const QString &value);
    void setExpr1(const QString &value);
    void setExpr2(const QString &value);
    void setExpr3(const QString &value);
    void setSearchLetter1(const QString &value);
    void setSearchLetter2(const QString &value);

    Q_INVOKABLE QStringList defaultBoundaryTexts() const;
    Q_INVOKABLE QString validatePiecewiseExpression(const QString &value) const;
    Q_INVOKABLE QString validateBoundary(const QString &value) const;
    Q_INVOKABLE QString validateSamples(const QString &value) const;
    Q_INVOKABLE void computePiecewise(int samples = 100);
    // boundaries — список из шести строк: [l1, r1, l2, r2, l3, r3].
    Q_INVOKABLE void computePiecewiseWithRanges(int samples, const QVariantList &boundaries);
    Q_INVOKABLE void analyzeName();

signals:
    void points1Changed();
    void points2Changed();
    void points3Changed();
    void testPointsChanged();
    void expr1Changed();
    void expr2Changed();
    void expr3Changed();
    void piecewiseErrorChanged();

    void fullNameChanged();
    void initialsChanged();
    void aIndexesChanged();
    void letterIndexesChanged();
    void searchLettersChanged();
    void hasYuChanged();
    void nameErrorChanged();

private:
    static QVariantList toVariantList(const QVector<QPointF> &points);
    static QVariantList rowsToVariantList(const QVector<PiecewiseTableRow> &rows);
    void clearPiecewise();
    void applyEvaluation(const PiecewiseEvaluation &evaluation);
    void setPoints1(const QVariantList &points);
    void setPoints2(const QVariantList &points);
    void setPoints3(const QVariantList &points);
    void setTestPoints(const QVariantList &points);
    void setPiecewiseError(const QString &value);
    void setInitials(const QString &value);
    void setAIndexes(const QVariantList &value);
    void setLetterIndexes(const QVariantList &first, const QVariantList &second);
    void setHasYu(bool value);
    void setNameError(const QString &value);

    QVariantList m_points1;
    QVariantList m_points2;
    QVariantList m_points3;
    QVariantList m_testPoints;
    PiecewiseTableModel m_tableModel;

    QString m_expr1;
    QString m_expr2;
    QString m_expr3;
    QString m_piecewiseError;

    QString m_fullName;
    QString m_initials;
    QVariantList m_aIndexes;
    QVariantList m_letter1Indexes;
    QVariantList m_letter2Indexes;
    QString m_searchLetter1 = QStringLiteral("а");
    QString m_searchLetter2 = QStringLiteral("ю");
    bool m_hasYu = false;
    QString m_nameError;
    ValidatorService m_validator;
};
