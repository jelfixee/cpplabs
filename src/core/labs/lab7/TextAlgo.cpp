#include "TextAlgo.h"

#include <QChar>
#include <QHash>
#include <QMap>
#include <QStringList>

#include <algorithm>
#include <cmath>
#include <memory>
#include <queue>
#include <vector>

namespace {

struct HuffNode {
    int weight = 0;
    int order = 0;
    QString symbol;
    QString code;
    HuffNode *left = nullptr;
    HuffNode *right = nullptr;

    bool isLeaf() const { return left == nullptr && right == nullptr; }
};

struct HuffCompare {
    bool operator()(const HuffNode *a, const HuffNode *b) const
    {
        if (a->weight != b->weight)
            return a->weight > b->weight; // меньшая частота имеет приоритет
        return a->order > b->order;       // детерминированный порядок при равенстве
    }
};

using NodeStorage = std::vector<std::unique_ptr<HuffNode>>;

QMap<QChar, int> countChars(const QString &text)
{
    QMap<QChar, int> counts;
    for (QChar ch : text)
        ++counts[ch];
    return counts;
}

QString displaySymbol(QChar ch)
{
    switch (ch.unicode()) {
    case u' ':
        return QStringLiteral("␣");
    case u'\t':
        return QStringLiteral("\\t");
    case u'\n':
        return QStringLiteral("\\n");
    default:
        return QString(ch);
    }
}

HuffNode *makeLeaf(NodeStorage &storage, QChar symbol, int weight, int &order)
{
    auto node = std::make_unique<HuffNode>();
    node->symbol = symbol;
    node->weight = weight;
    node->order = order++;
    HuffNode *raw = node.get();
    storage.push_back(std::move(node));
    return raw;
}

HuffNode *makeBranch(NodeStorage &storage, HuffNode *left, HuffNode *right, int &order)
{
    auto node = std::make_unique<HuffNode>();
    node->weight = left->weight + right->weight;
    node->order = order++;
    node->left = left;
    node->right = right;
    HuffNode *raw = node.get();
    storage.push_back(std::move(node));
    return raw;
}

HuffNode *buildHuffmanTree(const QMap<QChar, int> &counts, NodeStorage &storage)
{
    if (counts.isEmpty())
        return nullptr;

    std::priority_queue<HuffNode *, std::vector<HuffNode *>, HuffCompare> queue;
    int order = 0;
    for (auto it = counts.constBegin(); it != counts.constEnd(); ++it) {
        queue.push(makeLeaf(storage, it.key(), it.value(), order));
    }

    while (queue.size() > 1) {
        HuffNode *left = queue.top();
        queue.pop();
        HuffNode *right = queue.top();
        queue.pop();
        queue.push(makeBranch(storage, left, right, order));
    }
    return queue.top();
}

struct WeightedSymbol {
    QChar symbol;
    int weight = 0;
};

HuffNode *buildShannonNode(const QVector<WeightedSymbol> &symbols,
                           NodeStorage &storage, int &order)
{
    if (symbols.isEmpty())
        return nullptr;
    if (symbols.size() == 1) {
        return makeLeaf(storage, symbols.first().symbol, symbols.first().weight, order);
    }

    int total = 0;
    for (const WeightedSymbol &item : symbols)
        total += item.weight;

    // Ищем разбиение, closest to half of the total probability mass.
    int bestSplit = 1;
    int bestDelta = std::abs(total - 2 * symbols.first().weight);
    int leftWeight = symbols.first().weight;
    for (int i = 1; i < symbols.size() - 1; ++i) {
        leftWeight += symbols.at(i).weight;
        const int delta = std::abs(total - 2 * leftWeight);
        if (delta < bestDelta) {
            bestDelta = delta;
            bestSplit = i + 1;
        }
    }

    HuffNode *node = makeBranch(storage,
                                buildShannonNode(symbols.mid(0, bestSplit), storage, order),
                                buildShannonNode(symbols.mid(bestSplit), storage, order),
                                order);
    // makeBranch computes weight from children; children are already built.
    return node;
}

HuffNode *buildShannonFanoTree(const QMap<QChar, int> &counts, NodeStorage &storage)
{
    if (counts.isEmpty())
        return nullptr;

    QVector<WeightedSymbol> symbols;
    symbols.reserve(counts.size());
    for (auto it = counts.constBegin(); it != counts.constEnd(); ++it) {
        symbols.append({it.key(), it.value()});
    }
    std::sort(symbols.begin(), symbols.end(), [](const WeightedSymbol &a, const WeightedSymbol &b) {
        if (a.weight != b.weight)
            return a.weight > b.weight;
        return a.symbol < b.symbol;
    });

    int order = 0;
    return buildShannonNode(symbols, storage, order);
}

void assignCodes(HuffNode *node, const QString &prefix)
{
    if (!node)
        return;
    if (node->isLeaf()) {
        node->code = prefix.isEmpty() ? QStringLiteral("0") : prefix;
        return;
    }
    assignCodes(node->left, prefix + QStringLiteral("0"));
    assignCodes(node->right, prefix + QStringLiteral("1"));
}

void collectCodes(const HuffNode *node, QHash<QChar, QString> &codes)
{
    if (!node)
        return;
    if (node->isLeaf()) {
        codes.insert(node->symbol.at(0), node->code);
        return;
    }
    collectCodes(node->left, codes);
    collectCodes(node->right, codes);
}

QVariantMap nodeToVariant(const HuffNode *node)
{
    QVariantMap result;
    if (!node)
        return result;

    result.insert(QStringLiteral("label"),
                  node->isLeaf()
                      ? QStringLiteral("%1 [%2]").arg(displaySymbol(node->symbol.at(0)), node->code)
                      : QStringLiteral("Σ %1").arg(node->weight));
    result.insert(QStringLiteral("symbol"), node->symbol);
    result.insert(QStringLiteral("weight"), node->weight);
    result.insert(QStringLiteral("code"), node->code);
    result.insert(QStringLiteral("isLeaf"), node->isLeaf());

    QVariantList children;
    if (node->left)
        children.append(nodeToVariant(node->left));
    if (node->right)
        children.append(nodeToVariant(node->right));
    result.insert(QStringLiteral("children"), children);
    return result;
}

bool isShannonFano(const QString &method)
{
    const QString normalized = method.trimmed().toLower();
    return normalized.contains(QStringLiteral("shannon")) ||
           normalized.contains(QStringLiteral("фан")) ||
           normalized.contains(QStringLiteral("шан"));
}

} // namespace

QString TextAlgo::normalize(QString text)
{
    QString collapsed;
    collapsed.reserve(text.size());
    bool pendingSpace = false;

    for (QChar ch : text) {
        if (ch.isSpace()) {
            pendingSpace = true;
            continue;
        }
        if (pendingSpace && !collapsed.isEmpty())
            collapsed.append(u' ');
        pendingSpace = false;
        collapsed.append(ch);
    }

    return collapsed.toLower();
}

QVariantList TextAlgo::charFrequencies(QString text)
{
    const QString normalized = normalize(std::move(text));
    const QMap<QChar, int> counts = countChars(normalized);
    NodeStorage storage;
    HuffNode *tree = buildHuffmanTree(counts, storage);
    assignCodes(tree, QString());

    QHash<QChar, QString> codes;
    collectCodes(tree, codes);

    const int total = normalized.size();
    QVariantList rows;
    rows.reserve(counts.size());

    for (auto it = counts.constBegin(); it != counts.constEnd(); ++it) {
        const QChar ch = it.key();
        QVariantMap row;
        row.insert(QStringLiteral("char"), QString(ch));
        row.insert(QStringLiteral("symbol"), displaySymbol(ch));
        row.insert(QStringLiteral("count"), it.value());
        row.insert(QStringLiteral("frequency"),
                   total > 0 ? 100.0 * it.value() / total : 0.0);
        row.insert(QStringLiteral("code"), codes.value(ch));
        rows.append(row);
    }

    std::sort(rows.begin(), rows.end(), [](const QVariant &a, const QVariant &b) {
        const QVariantMap left = a.toMap();
        const QVariantMap right = b.toMap();
        if (left.value(QStringLiteral("count")).toInt() != right.value(QStringLiteral("count")).toInt())
            return left.value(QStringLiteral("count")).toInt() > right.value(QStringLiteral("count")).toInt();
        return left.value(QStringLiteral("char")).toString() < right.value(QStringLiteral("char")).toString();
    });

    return rows;
}

QVariantList TextAlgo::codeTable(QString text, QString method)
{
    const QString normalized = normalize(std::move(text));
    const QMap<QChar, int> counts = countChars(normalized);
    NodeStorage storage;
    HuffNode *tree = isShannonFano(method)
                         ? buildShannonFanoTree(counts, storage)
                         : buildHuffmanTree(counts, storage);
    assignCodes(tree, QString());
    QHash<QChar, QString> codes;
    collectCodes(tree, codes);

    const int total = normalized.size();
    QVariantList rows;
    rows.reserve(counts.size());
    for (auto it = counts.constBegin(); it != counts.constEnd(); ++it) {
        QVariantMap row;
        row.insert(QStringLiteral("char"), QString(it.key()));
        row.insert(QStringLiteral("symbol"), displaySymbol(it.key()));
        row.insert(QStringLiteral("count"), it.value());
        row.insert(QStringLiteral("frequency"),
                   total > 0 ? 100.0 * it.value() / total : 0.0);
        row.insert(QStringLiteral("code"), codes.value(it.key()));
        rows.append(row);
    }

    std::sort(rows.begin(), rows.end(), [](const QVariant &a, const QVariant &b) {
        const QVariantMap left = a.toMap();
        const QVariantMap right = b.toMap();
        if (left.value(QStringLiteral("count")).toInt() != right.value(QStringLiteral("count")).toInt())
            return left.value(QStringLiteral("count")).toInt() > right.value(QStringLiteral("count")).toInt();
        return left.value(QStringLiteral("char")).toString() < right.value(QStringLiteral("char")).toString();
    });
    return rows;
}

QVariantList TextAlgo::wordFrequencies(QString text)
{
    const QString normalized = normalize(std::move(text));
    const QStringList words = normalized.split(u' ', Qt::SkipEmptyParts);

    QMap<QString, int> counts;
    for (const QString &word : words)
        ++counts[word];

    const int total = words.size();
    QVariantList rows;
    rows.reserve(counts.size());

    for (auto it = counts.constBegin(); it != counts.constEnd(); ++it) {
        QVariantMap row;
        row.insert(QStringLiteral("word"), it.key());
        row.insert(QStringLiteral("count"), it.value());
        row.insert(QStringLiteral("frequency"),
                   total > 0 ? 100.0 * it.value() / total : 0.0);
        rows.append(row);
    }

    std::sort(rows.begin(), rows.end(), [](const QVariant &a, const QVariant &b) {
        const QVariantMap left = a.toMap();
        const QVariantMap right = b.toMap();
        if (left.value(QStringLiteral("count")).toInt() != right.value(QStringLiteral("count")).toInt())
            return left.value(QStringLiteral("count")).toInt() > right.value(QStringLiteral("count")).toInt();
        return left.value(QStringLiteral("word")).toString() < right.value(QStringLiteral("word")).toString();
    });

    return rows;
}

QVariantMap TextAlgo::buildCodeTree(QString text, QString method)
{
    const QMap<QChar, int> counts = countChars(normalize(std::move(text)));
    NodeStorage storage;
    HuffNode *tree = isShannonFano(method)
                         ? buildShannonFanoTree(counts, storage)
                         : buildHuffmanTree(counts, storage);
    assignCodes(tree, QString());
    return nodeToVariant(tree);
}

double TextAlgo::entropy(QString text)
{
    const QMap<QChar, int> counts = countChars(normalize(std::move(text)));
    int total = 0;
    for (int count : counts)
        total += count;
    if (total == 0)
        return 0.0;

    double result = 0.0;
    for (int count : counts) {
        const double p = static_cast<double>(count) / total;
        result -= p * std::log2(p);
    }
    return result;
}

double TextAlgo::averageCodeLength(QString text, QString method)
{
    const QString normalized = normalize(std::move(text));
    const QMap<QChar, int> counts = countChars(normalized);
    NodeStorage storage;
    HuffNode *tree = isShannonFano(method)
                         ? buildShannonFanoTree(counts, storage)
                         : buildHuffmanTree(counts, storage);
    assignCodes(tree, QString());
    QHash<QChar, QString> codes;
    collectCodes(tree, codes);

    int total = 0;
    int weightedLength = 0;
    for (auto it = counts.constBegin(); it != counts.constEnd(); ++it) {
        total += it.value();
        weightedLength += it.value() * codes.value(it.key()).size();
    }
    return total > 0 ? static_cast<double>(weightedLength) / total : 0.0;
}
