#pragma once

#include <QChar>
#include <QString>

class AsciiCategoryAlgo
{
public:
    static bool isAscii(QChar c);
    // Истина для управляющих символов (старшие 3 бита == 000) и DEL (0x7f).
    static bool isControlOrDel(QChar c);
    static QString bitsString(QChar c);
};
