#include "HexWidthAlgo.h"

#include <climits>
#include <cstdint>

#include <QString>

#include "core/labs/lab4/RadixConversionAlgo.h"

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
    // Те же значения, что и в блок-схеме: деление с выделением остатков.
    values.insert(QStringLiteral("binary"), RadixConversionAlgo::convert(number, 2));
    values.insert(QStringLiteral("octal"), RadixConversionAlgo::convert(number, 8));
    values.insert(QStringLiteral("decimal"), RadixConversionAlgo::convert(number, 10));
    values.insert(QStringLiteral("hexadecimal"), RadixConversionAlgo::convert(number, 16));
    return values;
}
