#pragma once

#include <QObject>
#include <QString>
#include <QVariantList>
#include <QtQml/qqmlregistration.h>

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

    Q_PROPERTY(QString fullName READ fullName WRITE setFullName NOTIFY fullNameChanged)
    Q_PROPERTY(QString initials READ initials NOTIFY initialsChanged)
    Q_PROPERTY(QVariantList aIndexes READ aIndexes NOTIFY aIndexesChanged)
    Q_PROPERTY(bool hasYu READ hasYu NOTIFY hasYuChanged)
    Q_PROPERTY(QString nameError READ nameError NOTIFY nameErrorChanged)

    QVariantList points1() const;
    QVariantList points2() const;
    QVariantList points3() const;
    QVariantList testPoints() const;

    QString fullName() const;
    QString initials() const;
    QVariantList aIndexes() const;
    bool hasYu() const;
    QString nameError() const;

    void setFullName(const QString &value);

    Q_INVOKABLE void computePiecewise(int samples = 100);
    Q_INVOKABLE void analyzeName();

signals:
    void points1Changed();
    void points2Changed();
    void points3Changed();
    void testPointsChanged();

    void fullNameChanged();
    void initialsChanged();
    void aIndexesChanged();
    void hasYuChanged();
    void nameErrorChanged();

private:
    static QVariantList toVariantList(const QVector<QPointF> &points);
    void setPoints1(const QVariantList &points);
    void setPoints2(const QVariantList &points);
    void setPoints3(const QVariantList &points);
    void setTestPoints(const QVariantList &points);
    void setInitials(const QString &value);
    void setAIndexes(const QVariantList &value);
    void setHasYu(bool value);
    void setNameError(const QString &value);

    QVariantList m_points1;
    QVariantList m_points2;
    QVariantList m_points3;
    QVariantList m_testPoints;

    QString m_fullName;
    QString m_initials;
    QVariantList m_aIndexes;
    bool m_hasYu = false;
    QString m_nameError;
};
