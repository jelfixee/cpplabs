#pragma once

#include <QAbstractItemModel>
#include <QAbstractTableModel>
#include <QColor>
#include <QFutureWatcher>
#include <QObject>
#include <QPointer>
#include <QString>
#include <QStringList>
#include <QVariantList>
#include <QVariantMap>
#include <QVector>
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
    Q_PROPERTY(QAbstractTableModel *codesModel READ codesModel CONSTANT)
    Q_PROPERTY(double entropy READ entropy NOTIFY analysisFinished)
    Q_PROPERTY(double huffmanAvgLength READ huffmanAvgLength NOTIFY analysisFinished)
    Q_PROPERTY(double shannonAvgLength READ shannonAvgLength NOTIFY analysisFinished)
    Q_PROPERTY(QString method READ method WRITE setMethod NOTIFY methodChanged)
    Q_PROPERTY(QString comparisonText READ comparisonText NOTIFY analysisFinished)
    // Цвета узлов задаются темой из QML; дерево доступно только для просмотра.
    Q_PROPERTY(QColor nodeLabelColor READ nodeLabelColor WRITE setNodeLabelColor NOTIFY nodeColorsChanged)
    Q_PROPERTY(QColor nodeBackColor READ nodeBackColor WRITE setNodeBackColor NOTIFY nodeColorsChanged)
    Q_PROPERTY(QColor nodeBorderColor READ nodeBorderColor WRITE setNodeBorderColor NOTIFY nodeColorsChanged)

    QAbstractTableModel *charFreqModel();
    QAbstractTableModel *wordFreqModel();
    QAbstractItemModel *treeModel();
    QAbstractTableModel *codesModel();
    QString normalizedText() const;
    QString errorText() const;
    bool busy() const;
    int symbolCount() const;
    int wordCount() const;
    int nodeCount() const;
    double entropy() const;
    double huffmanAvgLength() const;
    double shannonAvgLength() const;
    QString method() const;
    QString comparisonText() const;

    QColor nodeLabelColor() const;
    QColor nodeBackColor() const;
    QColor nodeBorderColor() const;
    void setNodeLabelColor(const QColor &value);
    void setNodeBackColor(const QColor &value);
    void setNodeBorderColor(const QColor &value);

    Q_INVOKABLE void setMethod(const QString &method);
    Q_INVOKABLE void analyze(QString text);
    Q_INVOKABLE QString chooseFile();
    Q_INVOKABLE void buildGraph(QObject *graph);
    Q_INVOKABLE void applyLayout();
    Q_INVOKABLE QObject *rootNode() const;

signals:
    void analysisFinished();
    void errorTextChanged();
    void busyChanged();
    void methodChanged();
    void nodeColorsChanged();

private:
    void onAnalysisFinished();
    void applyAnalysisResult(const QVariantMap &result);
    void applyMethod();
    void applyNodeColors();
    void setErrorText(const QString &value);
    void setBusy(bool value);
    void countNodes(const Lab7TreeNode *node, int &counter) const;

    QString m_text;
    QString m_normalizedText;
    QString m_errorText;
    QString m_method = QStringLiteral("huffman");
    QString m_comparisonText;
    QColor m_nodeLabelColor = QColor(Qt::white);
    QColor m_nodeBackColor = QColor(QStringLiteral("#37474f"));
    QColor m_nodeBorderColor = QColor(QStringLiteral("#78909c"));
    QVariantMap m_analysis;
    bool m_busy = false;
    int m_symbolCount = 0;
    int m_wordCount = 0;
    int m_nodeCount = 0;
    double m_entropy = 0.0;
    double m_huffmanAvgLength = 0.0;
    double m_shannonAvgLength = 0.0;

    Lab7TableModel m_charFreqModel;
    Lab7TableModel m_wordFreqModel;
    Lab7TableModel m_codesModel;
    Lab7TreeModel m_treeModel;
    QPointer<QObject> m_rootNode;
    QVector<QPointer<QObject>> m_graphNodes;
    QFutureWatcher<QVariantMap> m_watcher;
};
