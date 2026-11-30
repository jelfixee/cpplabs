#include "HexWidthAlgo.h"

#include <climits>
#include <cstdint>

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
