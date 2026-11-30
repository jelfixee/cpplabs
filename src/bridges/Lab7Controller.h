#pragma once

#include <QAbstractItemModel>
#include <QAbstractTableModel>
#include <QFutureWatcher>
#include <QObject>
#include <QPointer>
#include <QString>
#include <QStringList>
#include <QVariantList>
#include <QVariantMap>
#include <QtQml/qqmlregistration.h>

#include <memory>
#include <vector>

struct Lab7TreeNode {
    QString label;
    QString symbol;
    QString code;
    int weight = 0;
    bool isLeaf = false;
    Lab7TreeNode *parent = nullptr;
    std::vector<std::unique_ptr<Lab7TreeNode>> children;
};

class Lab7TableModel : public QAbstractTableModel
{
    Q_OBJECT

public:
    explicit Lab7TableModel(QObject *parent = nullptr);

    void setColumns(const QStringList &roles, const QStringList &headers);
    void setRows(const QVariantList &rows);

    int rowCount(const QModelIndex &parent = QModelIndex()) const override;
    int columnCount(const QModelIndex &parent = QModelIndex()) const override;
    QVariant data(const QModelIndex &index, int role = Qt::DisplayRole) const override;
    QVariant headerData(int section, Qt::Orientation orientation,
                        int role = Qt::DisplayRole) const override;

private:
    QStringList m_roles;
    QStringList m_headers;
    QVariantList m_rows;
};

class Lab7TreeModel : public QAbstractItemModel
{
    Q_OBJECT

public:
    enum Role {
        LabelRole = Qt::UserRole + 1,
        SymbolRole,
        CodeRole,
        WeightRole,
        IsLeafRole
    };
    Q_ENUM(Role)

    explicit Lab7TreeModel(QObject *parent = nullptr);

    void setTree(const QVariantMap &root);
    const Lab7TreeNode *rootNode() const;
    bool isEmpty() const;

    QModelIndex index(int row, int column,
                      const QModelIndex &parent = QModelIndex()) const override;
    QModelIndex parent(const QModelIndex &child) const override;
    int rowCount(const QModelIndex &parent = QModelIndex()) const override;
    int columnCount(const QModelIndex &parent = QModelIndex()) const override;
    QVariant data(const QModelIndex &index, int role = Qt::DisplayRole) const override;
    QHash<int, QByteArray> roleNames() const override;

private:
    Lab7TreeNode *nodeFromIndex(const QModelIndex &index) const;

    std::unique_ptr<Lab7TreeNode> m_root;
};

class Lab7Controller : public QObject
{
    Q_OBJECT
    QML_ELEMENT

public:
    explicit Lab7Controller(QObject *parent = nullptr);

    Q_PROPERTY(QAbstractTableModel *charFreqModel READ charFreqModel CONSTANT)
    Q_PROPERTY(QAbstractTableModel *wordFreqModel READ wordFreqModel CONSTANT)
    Q_PROPERTY(QAbstractItemModel *treeModel READ treeModel CONSTANT)
    Q_PROPERTY(QString normalizedText READ normalizedText NOTIFY analysisFinished)
    Q_PROPERTY(QString errorText READ errorText NOTIFY errorTextChanged)
    Q_PROPERTY(bool busy READ busy NOTIFY busyChanged)
    Q_PROPERTY(int symbolCount READ symbolCount NOTIFY analysisFinished)
    Q_PROPERTY(int wordCount READ wordCount NOTIFY analysisFinished)
    Q_PROPERTY(int nodeCount READ nodeCount NOTIFY analysisFinished)

    QAbstractTableModel *charFreqModel();
    QAbstractTableModel *wordFreqModel();
    QAbstractItemModel *treeModel();
    QString normalizedText() const;
    QString errorText() const;
    bool busy() const;
    int symbolCount() const;
    int wordCount() const;
    int nodeCount() const;

    Q_INVOKABLE void analyze(QString text);
    Q_INVOKABLE QString chooseFile();
    Q_INVOKABLE void buildGraph(QObject *graph);
    Q_INVOKABLE void applyLayout(QObject *layout);
    Q_INVOKABLE QObject *rootNode() const;

signals:
    void analysisFinished();
    void errorTextChanged();
    void busyChanged();

private:
    void onAnalysisFinished();
    void setErrorText(const QString &value);
    void setBusy(bool value);
    void countNodes(const Lab7TreeNode *node, int &counter) const;

    QString m_normalizedText;
    QString m_errorText;
    bool m_busy = false;
    int m_symbolCount = 0;
    int m_wordCount = 0;
    int m_nodeCount = 0;

    Lab7TableModel m_charFreqModel;
    Lab7TableModel m_wordFreqModel;
    Lab7TreeModel m_treeModel;
    QPointer<QObject> m_rootNode;
    QFutureWatcher<QVariantMap> m_watcher;
};
