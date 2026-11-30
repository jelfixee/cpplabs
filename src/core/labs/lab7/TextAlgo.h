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

    // Частоты символов нормализованного текста.
    // Элемент результата: { char, symbol, count, frequency, code }.
    static QVariantList charFrequencies(QString text);

    // Частоты слов нормализованного текста.
    // Элемент результата: { word, count, frequency }.
    static QVariantList wordFrequencies(QString text);

    // Дерево Хаффмана по символам нормализованного текста.
    // Узел: { label, symbol, weight, code, isLeaf, children }.
    static QVariantMap buildCodeTree(QString text);
};
