#include "HexWidthAlgo.h"

#include <climits>
#include <cstdint>

#include <QString>

int HexWidthAlgo::hexWidth()
{
    static_assert(CHAR_BIT == 8, "Lab4 assumes 8-bit bytes");

    // unsigned избегаем переполнения знакового int при последнем сдвиге
    std::uint32_t value = 1;
    int count = 0;
    do {
        value <<= 4;
        ++count;
    } while (value != 0);

    return count;
}

QVariantMap HexWidthAlgo::radixValues()
{
    constexpr std::uint64_t maxValue = 0xffffffffull;
    const qulonglong number = static_cast<qulonglong>(maxValue);
    QVariantMap values;
    values.insert(QStringLiteral("binary"), QString::number(number, 2));
    values.insert(QStringLiteral("octal"), QString::number(number, 8));
    values.insert(QStringLiteral("decimal"), QString::number(number, 10));
    values.insert(QStringLiteral("hexadecimal"), QString::number(number, 16).toUpper());
    return values;
}
