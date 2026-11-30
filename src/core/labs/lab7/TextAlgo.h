#pragma once

#include <QString>
#include <QVariantList>
#include <QVariantMap>

class TextAlgo
{
public:
    // Приводит текст к нижнему регистру и схлопывает пробельные символы
    // (включая переводы строк) в одиночный пробел.
    static QString normalize(QString text);

    // Частоты символов нормализованного текста. Код вычисляется методом Хаффмана.
    // Элемент результата: { char, symbol, count, frequency, code }.
    static QVariantList charFrequencies(QString text);

    // Частоты слов нормализованного текста.
    // Элемент результата: { word, count, frequency }.
    static QVariantList wordFrequencies(QString text);

    // Дерево кодирования. method: "huffman" (снизу вверх) или
    // "shannon" / "shannon-fano" (сверху вниз).
    // Узел: { label, symbol, weight, code, isLeaf, children }.
    static QVariantMap buildCodeTree(QString text, QString method = {});

    // Таблица кодов для выбранного метода: { symbol, count, frequency, code }.
    static QVariantList codeTable(QString text, QString method = {});

    // Энтропия H = -sum(p_i * log2(p_i)), бит на символ.
    static double entropy(QString text);

    // Средняя длина кода для выбранного метода, бит на символ.
    static double averageCodeLength(QString text, QString method = {});
};
