#include "AsciiCategoryAlgo.h"

#include <cstdint>

bool AsciiCategoryAlgo::isAscii(QChar c)
{
    return c.unicode() <= 0x7fu;
}

bool AsciiCategoryAlgo::isControlOrDel(QChar c)
{
    if (!isAscii(c)) {
        return false;
    }

    const std::uint8_t value = static_cast<std::uint8_t>(c.unicode());
    return (value >> 5) == 0 || value == 0x7fu;
}

QString AsciiCategoryAlgo::bitsString(QChar c)
{
    const std::uint8_t value = static_cast<std::uint8_t>(c.unicode() & 0xffu);
    QString bits;
    bits.reserve(8);
    for (int bit = 7; bit >= 0; --bit) {
        bits += ((value >> bit) & 1u) ? QChar(u'1') : QChar(u'0');
    }
    return bits;
}
