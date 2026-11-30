#include "Lab7Controller.h"

#include <QFile>
#include <QFileDialog>
#include <QMetaObject>
#include <QStringConverter>
#include <QTextStream>
#include <QtConcurrent/QtConcurrentRun>

#include <functional>

#include <QColor>
#include <QHash>
#include <QPointF>
#include <QQuickItem>

#include <qanEdge.h>
#include <qanGraph.h>
#include <qanNode.h>
#include <qanNodeItem.h>
#include <qanStyle.h>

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
    m_codesModel.setColumns(
        { QStringLiteral("symbol"), QStringLiteral("huffmanCode"),
          QStringLiteral("shannonCode"), QStringLiteral("frequency") },
        { QStringLiteral("Символ"), QStringLiteral("Хаффман"),
          QStringLiteral("Шеннон–Фано"), QStringLiteral("Частота") });

    connect(&m_watcher, &QFutureWatcher<QVariantMap>::finished,
            this, &Lab7Controller::onAnalysisFinished);
}

QAbstractTableModel *Lab7Controller::charFreqModel() { return &m_charFreqModel; }
QAbstractTableModel *Lab7Controller::wordFreqModel() { return &m_wordFreqModel; }
QAbstractTableModel *Lab7Controller::codesModel() { return &m_codesModel; }
QAbstractItemModel *Lab7Controller::treeModel() { return &m_treeModel; }
QString Lab7Controller::normalizedText() const { return m_normalizedText; }
QString Lab7Controller::errorText() const { return m_errorText; }
bool Lab7Controller::busy() const { return m_busy; }
int Lab7Controller::symbolCount() const { return m_symbolCount; }
int Lab7Controller::wordCount() const { return m_wordCount; }
int Lab7Controller::nodeCount() const { return m_nodeCount; }
double Lab7Controller::entropy() const { return m_entropy; }
double Lab7Controller::huffmanAvgLength() const { return m_huffmanAvgLength; }
double Lab7Controller::shannonAvgLength() const { return m_shannonAvgLength; }
QString Lab7Controller::method() const { return m_method; }
QString Lab7Controller::comparisonText() const { return m_comparisonText; }

QColor Lab7Controller::nodeLabelColor() const { return m_nodeLabelColor; }
QColor Lab7Controller::nodeBackColor() const { return m_nodeBackColor; }
QColor Lab7Controller::nodeBorderColor() const { return m_nodeBorderColor; }

void Lab7Controller::setNodeLabelColor(const QColor &value)
{
    if (m_nodeLabelColor == value) {
        return;
    }
    m_nodeLabelColor = value;
    applyNodeColors();
    emit nodeColorsChanged();
}

void Lab7Controller::setNodeBackColor(const QColor &value)
{
    if (m_nodeBackColor == value) {
        return;
    }
    m_nodeBackColor = value;
    applyNodeColors();
    emit nodeColorsChanged();
}

void Lab7Controller::setNodeBorderColor(const QColor &value)
{
    if (m_nodeBorderColor == value) {
        return;
    }
    m_nodeBorderColor = value;
    applyNodeColors();
    emit nodeColorsChanged();
}

void Lab7Controller::applyNodeColors()
{
    for (const QPointer<QObject> &holder : m_graphNodes) {
        auto *node = qobject_cast<qan::Node *>(holder.data());
        qan::NodeItem *item = node ? node->getItem() : nullptr;
        if (!item) {
            continue;
        }
        qan::NodeStyle *style = item->getStyle();
        if (!style) {
            style = new qan::NodeStyle(item);
            item->setStyle(style);
        }
        style->setLabelColor(m_nodeLabelColor);
        style->setBackColor(m_nodeBackColor);
        style->setBorderColor(m_nodeBorderColor);
    }
}

void Lab7Controller::setMethod(const QString &method)
{
    const QString lowered = method.trimmed().toLower();
    const QString normalized =
        (lowered.contains(QStringLiteral("shannon")) ||
         lowered.contains(QStringLiteral("шан")) ||
         lowered.contains(QStringLiteral("фан")))
            ? QStringLiteral("shannon")
            : QStringLiteral("huffman");

    if (m_method == normalized) {
        return;
    }
    m_method = normalized;
    emit methodChanged();
    if (!m_analysis.isEmpty()) {
        applyMethod();
        emit analysisFinished();
    }
}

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
    m_text = text;

    auto future = QtConcurrent::run([text]() {
        QVariantMap result;
        result.insert(QStringLiteral("normalized"), TextAlgo::normalize(text));
        result.insert(QStringLiteral("chars"), TextAlgo::charFrequencies(text));
        result.insert(QStringLiteral("words"), TextAlgo::wordFrequencies(text));
        result.insert(QStringLiteral("huffmanTree"), TextAlgo::buildCodeTree(text, QStringLiteral("huffman")));
        result.insert(QStringLiteral("shannonTree"), TextAlgo::buildCodeTree(text, QStringLiteral("shannon")));
        result.insert(QStringLiteral("huffmanCodes"), TextAlgo::codeTable(text, QStringLiteral("huffman")));
        result.insert(QStringLiteral("shannonCodes"), TextAlgo::codeTable(text, QStringLiteral("shannon")));
        result.insert(QStringLiteral("entropy"), TextAlgo::entropy(text));
        result.insert(QStringLiteral("huffmanAvg"), TextAlgo::averageCodeLength(text, QStringLiteral("huffman")));
        result.insert(QStringLiteral("shannonAvg"), TextAlgo::averageCodeLength(text, QStringLiteral("shannon")));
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
    m_graphNodes.clear();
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
        qan::NodeItem *item = node->getItem();
        if (item) {
            item->setProperty("ratio", 0.75);

            // Диаграмма только для просмотра: узлы нельзя перетаскивать,
            // изменять размер или выделять — раскладку задаёт контроллер.
            item->setDraggable(false);
            item->setResizable(false);
            item->setSelectable(false);

            qan::NodeStyle *style = item->getStyle();
            if (!style) {
                style = new qan::NodeStyle(item);
                item->setStyle(style);
            }
            style->setLabelColor(m_nodeLabelColor);
            style->setBackColor(m_nodeBackColor);
            style->setBorderColor(m_nodeBorderColor);
        }

        m_graphNodes.append(QPointer<QObject>(node));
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

namespace {

constexpr double kLeafSpacing = 170.0;
constexpr double kLevelSpacing = 110.0;

QQuickItem *itemAt(const QVector<QPointer<QObject>> &nodes, int index)
{
    if (index < 0 || index >= nodes.size()) {
        return nullptr;
    }
    auto *node = qobject_cast<qan::Node *>(nodes.at(index).data());
    return node ? node->getItem() : nullptr;
}

// Раскладка сверху вниз: листья идут слева направо с фиксированным шагом,
// родитель размещается по центру диапазона своих листьев. Поэтому левый
// потомок всегда левее родителя, правый — правее, а узлы одного уровня не
// перекрываются. Позиции назначаются реальным QQuickItem-ам узлов графа.
void placeBranch(const Lab7TreeNode *treeNode,
                 const QVector<QPointer<QObject>> &graphNodes,
                 int &nodeIndex, double &nextLeafX,
                 double y)
{
    if (!treeNode || nodeIndex >= graphNodes.size()) {
        return;
    }

    const int currentIndex = nodeIndex++;
    QQuickItem *item = itemAt(graphNodes, currentIndex);
    double x = nextLeafX;

    if (!treeNode->children.empty()) {
        const double firstLeafX = nextLeafX;
        for (const auto &child : treeNode->children) {
            placeBranch(child.get(), graphNodes, nodeIndex, nextLeafX,
                        y + kLevelSpacing);
        }
        const double lastLeafX = nextLeafX - kLeafSpacing;
        x = (firstLeafX + lastLeafX) / 2.0;
    } else {
        nextLeafX += kLeafSpacing;
    }

    if (item) {
        item->setPosition(QPointF(x, y));
    }
}

} // namespace

void Lab7Controller::applyLayout()
{
    if (!m_rootNode || m_graphNodes.isEmpty()) {
        return;
    }

    const Lab7TreeNode *root = m_treeModel.rootNode();
    if (!root) {
        return;
    }

    int index = 0;
    double nextLeafX = 60.0;
    placeBranch(root, m_graphNodes, index, nextLeafX, 40.0);
}

QObject *Lab7Controller::rootNode() const
{
    return m_rootNode.data();
}

void Lab7Controller::onAnalysisFinished()
{
    setBusy(false);
    m_analysis = m_watcher.result();
    applyAnalysisResult(m_analysis);
    emit analysisFinished();
}

void Lab7Controller::applyAnalysisResult(const QVariantMap &result)
{
    m_normalizedText = result.value(QStringLiteral("normalized")).toString();
    m_charFreqModel.setRows(result.value(QStringLiteral("chars")).toList());
    m_wordFreqModel.setRows(result.value(QStringLiteral("words")).toList());
    m_entropy = result.value(QStringLiteral("entropy")).toDouble();
    m_huffmanAvgLength = result.value(QStringLiteral("huffmanAvg")).toDouble();
    m_shannonAvgLength = result.value(QStringLiteral("shannonAvg")).toDouble();
    m_symbolCount = m_charFreqModel.rowCount();
    m_wordCount = m_wordFreqModel.rowCount();
    applyMethod();
}

void Lab7Controller::applyMethod()
{
    const bool useShannon = m_method == QStringLiteral("shannon");
    m_treeModel.setTree(m_analysis.value(useShannon ? QStringLiteral("shannonTree")
                                                    : QStringLiteral("huffmanTree")).toMap());

    const QVariantList huffmanCodes = m_analysis.value(QStringLiteral("huffmanCodes")).toList();
    const QVariantList shannonCodes = m_analysis.value(QStringLiteral("shannonCodes")).toList();

    QHash<QString, QString> shannonBySymbol;
    for (const QVariant &item : shannonCodes) {
        const QVariantMap row = item.toMap();
        shannonBySymbol.insert(row.value(QStringLiteral("symbol")).toString(),
                               row.value(QStringLiteral("code")).toString());
    }

    QVariantList charRows;
    charRows.reserve(huffmanCodes.size());
    for (const QVariant &item : huffmanCodes) {
        const QVariantMap row = item.toMap();
        QVariantMap updated = row;
        if (!useShannon) {
            updated.insert(QStringLiteral("code"), row.value(QStringLiteral("code")).toString());
        } else {
            updated.insert(QStringLiteral("code"),
                           shannonBySymbol.value(row.value(QStringLiteral("symbol")).toString()));
        }
        charRows.append(updated);
    }

    QVariantList combinedRows;
    combinedRows.reserve(huffmanCodes.size());
    for (const QVariant &item : huffmanCodes) {
        const QVariantMap row = item.toMap();
        const QString symbol = row.value(QStringLiteral("symbol")).toString();
        QVariantMap combined;
        combined.insert(QStringLiteral("symbol"), symbol);
        combined.insert(QStringLiteral("huffmanCode"), row.value(QStringLiteral("code")).toString());
        combined.insert(QStringLiteral("shannonCode"), shannonBySymbol.value(symbol));
        combined.insert(QStringLiteral("frequency"), row.value(QStringLiteral("frequency")).toDouble());
        combinedRows.append(combined);
    }

    m_charFreqModel.setRows(charRows);
    m_codesModel.setRows(combinedRows);
    m_nodeCount = 0;
    countNodes(m_treeModel.rootNode(), m_nodeCount);

    const QString chosenLength = useShannon
        ? QString::number(m_shannonAvgLength, 'f', 3)
        : QString::number(m_huffmanAvgLength, 'f', 3);
    m_comparisonText = QStringLiteral(
        "Хаффман — снизу вверх: объединяет два наименьших веса, средняя длина %1 бит. "
        "Шеннон–Фано — сверху вниз: делит символы на две группы с близкой суммой частот, "
        "средняя длина %2 бит. Энтропия H = %3 бит/символ. Текущий метод: %4.")
        .arg(QString::number(m_huffmanAvgLength, 'f', 3))
        .arg(QString::number(m_shannonAvgLength, 'f', 3))
        .arg(QString::number(m_entropy, 'f', 3))
        .arg(chosenLength);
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
