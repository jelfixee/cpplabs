#pragma once

#include <QString>

#include <cstdint>

// Перевод беззнакового целого в систему счисления с основанием 2, 8, 10 или 16
// последовательным делением и сборкой остатков в обратном порядке.
class RadixConversionAlgo
{
public:
    static bool isSupportedBase(int base);
    static QString convert(std::uint64_t value, int base);
};
