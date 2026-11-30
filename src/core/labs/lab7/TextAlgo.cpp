#include "TextAlgo.h"

#include <QChar>
#include <QHash>
#include <QMap>
#include <QStringList>

#include <algorithm>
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

QMap<QChar, int> countChars(const QString &text)
{
    QMap<QChar, int> counts;
    for (QChar ch : text)
        ++counts[ch];
    return counts;
}

HuffNode *buildTree(const QMap<QChar, int> &counts,
                    std::vector<std::unique_ptr<HuffNode>> &storage)
{
    if (counts.isEmpty())
        return nullptr;

    std::priority_queue<HuffNode *, std::vector<HuffNode *>, HuffCompare> queue;
    int order = 0;

    for (auto it = counts.constBegin(); it != counts.constEnd(); ++it) {
        auto node = std::make_unique<HuffNode>();
        node->symbol = it.key();
        node->weight = it.value();
        node->order = order++;
        HuffNode *raw = node.get();
        storage.push_back(std::move(node));
        queue.push(raw);
    }

    while (queue.size() > 1) {
        HuffNode *left = queue.top();
        queue.pop();
        HuffNode *right = queue.top();
        queue.pop();

        auto parent = std::make_unique<HuffNode>();
        parent->weight = left->weight + right->weight;
        parent->order = order++;
        parent->left = left;
        parent->right = right;

        HuffNode *raw = parent.get();
        storage.push_back(std::move(parent));
        queue.push(raw);
    }

    return queue.top();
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

QVariantMap nodeToVariant(const HuffNode *node)
{
    QVariantMap result;
    if (!node)
        return result;

    result.insert(QStringLiteral("label"),
                  node->isLeaf() ? displaySymbol(node->symbol.at(0))
                                 : QStringLiteral("·"));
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
    std::vector<std::unique_ptr<HuffNode>> storage;
    HuffNode *tree = buildTree(countChars(normalized), storage);
    assignCodes(tree, QString());

    QHash<QChar, QString> codes;
    collectCodes(tree, codes);

    const QMap<QChar, int> counts = countChars(normalized);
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

QVariantMap TextAlgo::buildCodeTree(QString text)
{
    std::vector<std::unique_ptr<HuffNode>> storage;
    HuffNode *tree = buildTree(countChars(normalize(std::move(text))), storage);
    assignCodes(tree, QString());
    return nodeToVariant(tree);
}
