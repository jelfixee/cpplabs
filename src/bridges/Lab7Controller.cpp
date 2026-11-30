#include "Lab7Controller.h"

#include <QFile>
#include <QFileDialog>
#include <QMetaObject>
#include <QStringConverter>
#include <QTextStream>
#include <QtConcurrent/QtConcurrentRun>

#include <functional>

#include <qanEdge.h>
#include <qanGraph.h>
#include <qanNode.h>
#include <qanNodeItem.h>

#include "core/labs/lab7/TextAlgo.h"
#include "core/validation/ValidatorService.h"

namespace {

std::unique_ptr<Lab7TreeNode> nodeFromVariant(const QVariantMap &map,
                                              Lab7TreeNode *parent)
{
    if (map.isEmpty())
        return nullptr;

    auto node = std::make_unique<Lab7TreeNode>();
    node->parent = parent;
    node->label = map.value(QStringLiteral("label")).toString();
    node->symbol = map.value(QStringLiteral("symbol")).toString();
    node->code = map.value(QStringLiteral("code")).toString();
    node->weight = map.value(QStringLiteral("weight")).toInt();
    node->isLeaf = map.value(QStringLiteral("isLeaf")).toBool();

    const QVariantList children = map.value(QStringLiteral("children")).toList();
    for (const QVariant &child : children) {
        auto childNode = nodeFromVariant(child.toMap(), node.get());
        if (childNode)
            node->children.push_back(std::move(childNode));
    }
    return node;
}

} // namespace

Lab7TableModel::Lab7TableModel(QObject *parent)
    : QAbstractTableModel(parent)
{
}

void Lab7TableModel::setColumns(const QStringList &roles, const QStringList &headers)
{
    beginResetModel();
    m_roles = roles;
    m_headers = headers;
    endResetModel();
}

void Lab7TableModel::setRows(const QVariantList &rows)
{
    beginResetModel();
    m_rows = rows;
    endResetModel();
}

int Lab7TableModel::rowCount(const QModelIndex &parent) const
{
    return parent.isValid() ? 0 : m_rows.size();
}

int Lab7TableModel::columnCount(const QModelIndex &parent) const
{
    return parent.isValid() ? 0 : m_roles.size();
}

QVariant Lab7TableModel::data(const QModelIndex &index, int role) const
{
    if (!index.isValid() || role != Qt::DisplayRole ||
        index.row() < 0 || index.row() >= m_rows.size() ||
        index.column() < 0 || index.column() >= m_roles.size()) {
        return {};
    }

    const QVariant value = m_rows.at(index.row()).toMap().value(m_roles.at(index.column()));
    if (m_roles.at(index.column()) == QStringLiteral("frequency"))
        return QStringLiteral("%1 %").arg(value.toDouble(), 0, 'f', 1);
    return value;
}

QVariant Lab7TableModel::headerData(int section, Qt::Orientation orientation, int role) const
{
    if (role != Qt::DisplayRole || orientation != Qt::Horizontal ||
        section < 0 || section >= m_headers.size()) {
        return QAbstractTableModel::headerData(section, orientation, role);
    }
    return m_headers.at(section);
}

Lab7TreeModel::Lab7TreeModel(QObject *parent)
    : QAbstractItemModel(parent)
{
}

void Lab7TreeModel::setTree(const QVariantMap &root)
{
    beginResetModel();
    m_root = nodeFromVariant(root, nullptr);
    endResetModel();
}

const Lab7TreeNode *Lab7TreeModel::rootNode() const
{
    return m_root.get();
}

bool Lab7TreeModel::isEmpty() const
{
    return !m_root;
}

QModelIndex Lab7TreeModel::index(int row, int column, const QModelIndex &parent) const
{
    if (row < 0 || column < 0 || column >= columnCount(parent))
        return {};

    const Lab7TreeNode *parentNode = parent.isValid() ? nodeFromIndex(parent) : m_root.get();
    if (!parentNode || row >= static_cast<int>(parentNode->children.size()))
        return {};

    return createIndex(row, column,
                       const_cast<Lab7TreeNode *>(parentNode->children.at(row).get()));
}

QModelIndex Lab7TreeModel::parent(const QModelIndex &child) const
{
    if (!child.isValid())
        return {};

    const Lab7TreeNode *node = nodeFromIndex(child);
    const Lab7TreeNode *parentNode = node ? node->parent : nullptr;
    if (!parentNode || !parentNode->parent)
        return {}; // корневой узел дерева не имеет QModelIndex-родителя

    const auto &siblings = parentNode->parent->children;
    for (int row = 0; row < static_cast<int>(siblings.size()); ++row) {
        if (siblings.at(row).get() == parentNode)
            return createIndex(row, 0, const_cast<Lab7TreeNode *>(parentNode));
    }
    return {};
}

int Lab7TreeModel::rowCount(const QModelIndex &parent) const
{
    if (parent.isValid() && parent.column() != 0)
        return 0;

    const Lab7TreeNode *node = parent.isValid() ? nodeFromIndex(parent) : m_root.get();
    return node ? static_cast<int>(node->children.size()) : 0;
}

int Lab7TreeModel::columnCount(const QModelIndex &parent) const
{
    Q_UNUSED(parent)
    return 1;
}

QVariant Lab7TreeModel::data(const QModelIndex &index, int role) const
{
    const Lab7TreeNode *node = index.isValid() ? nodeFromIndex(index) : nullptr;
    if (!node)
        return {};

    switch (role) {
    case Qt::DisplayRole:
    case LabelRole:
        return node->label;
    case SymbolRole:
        return node->symbol;
    case CodeRole:
        return node->code;
    case WeightRole:
        return node->weight;
    case IsLeafRole:
        return node->isLeaf;
    default:
        return {};
    }
}

QHash<int, QByteArray> Lab7TreeModel::roleNames() const
{
    QHash<int, QByteArray> names = QAbstractItemModel::roleNames();
    names.insert(LabelRole, "label");
    names.insert(SymbolRole, "symbol");
    names.insert(CodeRole, "code");
    names.insert(WeightRole, "weight");
    names.insert(IsLeafRole, "isLeaf");
    return names;
}

Lab7TreeNode *Lab7TreeModel::nodeFromIndex(const QModelIndex &index) const
{
    if (!index.isValid())
        return nullptr;
    return static_cast<Lab7TreeNode *>(index.internalPointer());
}

Lab7Controller::Lab7Controller(QObject *parent)
    : QObject(parent)
{
    m_charFreqModel.setColumns(
        { QStringLiteral("symbol"), QStringLiteral("count"),
          QStringLiteral("frequency"), QStringLiteral("code") },
        { QStringLiteral("Символ"), QStringLiteral("Кол-во"),
          QStringLiteral("Частота"), QStringLiteral("Код") });
    m_wordFreqModel.setColumns(
        { QStringLiteral("word"), QStringLiteral("count"), QStringLiteral("frequency") },
        { QStringLiteral("Слово"), QStringLiteral("Кол-во"), QStringLiteral("Частота") });

    connect(&m_watcher, &QFutureWatcher<QVariantMap>::finished,
            this, &Lab7Controller::onAnalysisFinished);
}

QAbstractTableModel *Lab7Controller::charFreqModel() { return &m_charFreqModel; }
QAbstractTableModel *Lab7Controller::wordFreqModel() { return &m_wordFreqModel; }
QAbstractItemModel *Lab7Controller::treeModel() { return &m_treeModel; }
QString Lab7Controller::normalizedText() const { return m_normalizedText; }
QString Lab7Controller::errorText() const { return m_errorText; }
bool Lab7Controller::busy() const { return m_busy; }
int Lab7Controller::symbolCount() const { return m_symbolCount; }
int Lab7Controller::wordCount() const { return m_wordCount; }
int Lab7Controller::nodeCount() const { return m_nodeCount; }

void Lab7Controller::analyze(QString text)
{
    if (m_busy)
        return;

    ValidatorService validator;
    if (!validator.validateNotEmpty(text).isEmpty()) {
        setErrorText(QStringLiteral("Введите текст для анализа"));
        return;
    }

    setErrorText({});
    setBusy(true);

    auto future = QtConcurrent::run([text]() {
        QVariantMap result;
        result.insert(QStringLiteral("normalized"), TextAlgo::normalize(text));
        result.insert(QStringLiteral("chars"), TextAlgo::charFrequencies(text));
        result.insert(QStringLiteral("words"), TextAlgo::wordFrequencies(text));
        result.insert(QStringLiteral("tree"), TextAlgo::buildCodeTree(text));
        return result;
    });
    m_watcher.setFuture(future);
}

QString Lab7Controller::chooseFile()
{
    const QString path = QFileDialog::getOpenFileName(
        nullptr,
        QStringLiteral("Загрузить текст"),
        QString(),
        QStringLiteral("Текстовые файлы (*.txt *.md *.csv *.log);;Все файлы (*.*)"));
    if (path.isEmpty())
        return {};

    QFile file(path);
    if (!file.open(QIODevice::ReadOnly | QIODevice::Text)) {
        setErrorText(QStringLiteral("Не удалось открыть файл: %1").arg(path));
        return {};
    }

    QTextStream stream(&file);
    stream.setEncoding(QStringConverter::Utf8);
    const QString content = stream.readAll();
    setErrorText({});
    return content;
}

void Lab7Controller::buildGraph(QObject *graphObject)
{
    auto *graph = qobject_cast<qan::Graph *>(graphObject);
    if (!graph)
        return;

    graph->clear();
    m_rootNode.clear();
    m_nodeCount = 0;

    const Lab7TreeNode *root = m_treeModel.rootNode();
    if (!root)
        return;

    std::function<qan::Node *(const Lab7TreeNode *, qan::Node *)> insertNode =
        [&](const Lab7TreeNode *treeNode, qan::Node *parentNode) -> qan::Node * {
        qan::Node *node = graph->insertNode();
        if (!node)
            return nullptr;

        node->setProperty("label", treeNode->label);
        if (qan::NodeItem *item = node->getItem())
            item->setProperty("ratio", 0.75);
        ++m_nodeCount;

        for (const auto &child : treeNode->children) {
            qan::Node *childNode = insertNode(child.get(), node);
            if (!childNode || !node)
                continue;
            qan::Edge *edge = graph->insertEdge(node, childNode);
            if (edge && !child->code.isEmpty())
                edge->setLabel(child->code.right(1));
        }
        return node;
    };

    m_rootNode = insertNode(root, nullptr);
}

void Lab7Controller::applyLayout(QObject *layout)
{
    auto *root = qobject_cast<qan::Node *>(m_rootNode.data());
    if (!root || !layout)
        return;
    QMetaObject::invokeMethod(layout, "layout", Qt::DirectConnection,
                              Q_ARG(qan::Node *, root));
}

QObject *Lab7Controller::rootNode() const
{
    return m_rootNode.data();
}

void Lab7Controller::onAnalysisFinished()
{
    setBusy(false);
    const QVariantMap result = m_watcher.result();

    m_normalizedText = result.value(QStringLiteral("normalized")).toString();
    m_charFreqModel.setRows(result.value(QStringLiteral("chars")).toList());
    m_wordFreqModel.setRows(result.value(QStringLiteral("words")).toList());
    m_treeModel.setTree(result.value(QStringLiteral("tree")).toMap());

    m_symbolCount = m_charFreqModel.rowCount();
    m_wordCount = m_wordFreqModel.rowCount();
    m_nodeCount = 0;
    countNodes(m_treeModel.rootNode(), m_nodeCount);

    emit analysisFinished();
}

void Lab7Controller::setErrorText(const QString &value)
{
    if (m_errorText == value)
        return;
    m_errorText = value;
    emit errorTextChanged();
}

void Lab7Controller::setBusy(bool value)
{
    if (m_busy == value)
        return;
    m_busy = value;
    emit busyChanged();
}

void Lab7Controller::countNodes(const Lab7TreeNode *node, int &counter) const
{
    if (!node)
        return;
    ++counter;
    for (const auto &child : node->children)
        countNodes(child.get(), counter);
}
