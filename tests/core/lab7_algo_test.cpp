#include <catch2/catch_approx.hpp>
#include <catch2/catch_test_macros.hpp>

#include "core/labs/lab7/TextAlgo.h"

#include <QJsonDocument>
#include <QSet>
#include <QStringList>

namespace {

void collectCodes(const QVariantMap &node, QStringList &codes)
{
    if (node.isEmpty())
        return;
    if (node.value(QStringLiteral("isLeaf")).toBool())
        codes.append(node.value(QStringLiteral("code")).toString());
    for (const QVariant &child : node.value(QStringLiteral("children")).toList())
        collectCodes(child.toMap(), codes);
}

} // namespace

TEST_CASE("TextAlgo normalizes text", "[lab7]") {
    REQUIRE(TextAlgo::normalize(QStringLiteral("  Hello   WORLD\n")) ==
            QStringLiteral("hello world"));
    REQUIRE(TextAlgo::normalize(QString()).isEmpty());
}

TEST_CASE("TextAlgo counts characters and words", "[lab7]") {
    const QVariantList chars = TextAlgo::charFrequencies(QStringLiteral("Aaabb"));
    REQUIRE(chars.size() == 2);

    const QVariantMap first = chars.first().toMap();
    REQUIRE(first.value(QStringLiteral("char")).toString() == QStringLiteral("a"));
    REQUIRE(first.value(QStringLiteral("count")).toInt() == 3);
    REQUIRE(first.value(QStringLiteral("frequency")).toDouble() == Catch::Approx(60.0));

    const QVariantList words = TextAlgo::wordFrequencies(QStringLiteral("Hello HELLO world"));
    REQUIRE(words.size() == 2);
    REQUIRE(words.first().toMap().value(QStringLiteral("word")).toString() ==
            QStringLiteral("hello"));
    REQUIRE(words.first().toMap().value(QStringLiteral("count")).toInt() == 2);
}

TEST_CASE("TextAlgo builds a prefix-free Huffman tree", "[lab7]") {
    const QVariantMap tree = TextAlgo::buildCodeTree(QStringLiteral("aaabbccccdde"));
    REQUIRE_FALSE(tree.isEmpty());
    REQUIRE(tree.value(QStringLiteral("weight")).toInt() == 12);

    QStringList codes;
    collectCodes(tree, codes);
    REQUIRE(codes.size() == 5);

    QSet<QString> unique;
    for (const QString &code : codes) {
        REQUIRE_FALSE(code.isEmpty());
        REQUIRE_FALSE(unique.contains(code));
        unique.insert(code);
    }
    for (int i = 0; i < codes.size(); ++i) {
        for (int j = 0; j < codes.size(); ++j) {
            if (i == j)
                continue;
            REQUIRE_FALSE(codes.at(j).startsWith(codes.at(i)));
        }
    }

    REQUIRE(TextAlgo::buildCodeTree(QString()).isEmpty());
}

TEST_CASE("TextAlgo builds a prefix-free Shannon-Fano tree", "[lab7]") {
    const QVariantMap tree =
        TextAlgo::buildCodeTree(QStringLiteral("aaabbccccdde"), QStringLiteral("shannon"));
    REQUIRE_FALSE(tree.isEmpty());

    QStringList codes;
    collectCodes(tree, codes);
    REQUIRE(codes.size() == 5);

    QSet<QString> unique;
    for (const QString &code : codes) {
        REQUIRE_FALSE(code.isEmpty());
        REQUIRE_FALSE(unique.contains(code));
        unique.insert(code);
    }
    for (int i = 0; i < codes.size(); ++i) {
        for (int j = 0; j < codes.size(); ++j) {
            if (i != j)
                REQUIRE_FALSE(codes.at(j).startsWith(codes.at(i)));
        }
    }

    const QVariantMap huffmanTree =
        TextAlgo::buildCodeTree(QStringLiteral("aaabbccccdde"), QStringLiteral("huffman"));
    REQUIRE(QJsonDocument::fromVariant(huffmanTree).toJson(QJsonDocument::Compact) !=
            QJsonDocument::fromVariant(tree).toJson(QJsonDocument::Compact));
}

TEST_CASE("TextAlgo computes entropy and average code lengths", "[lab7]") {
    REQUIRE(TextAlgo::entropy(QStringLiteral("aaabb")) ==
            Catch::Approx(0.9709505944546686));

    REQUIRE(TextAlgo::averageCodeLength(QStringLiteral("aaabb"), QStringLiteral("huffman")) ==
            Catch::Approx(1.0));
    REQUIRE(TextAlgo::averageCodeLength(QStringLiteral("aaabb"), QStringLiteral("shannon")) ==
            Catch::Approx(1.0));

    const QVariantList codes =
        TextAlgo::codeTable(QStringLiteral("aaabb"), QStringLiteral("huffman"));
    REQUIRE(codes.size() == 2);
    for (const QVariant &item : codes) {
        REQUIRE_FALSE(item.toMap().value(QStringLiteral("code")).toString().isEmpty());
    }
}
