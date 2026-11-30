#include "FloatBitsAlgo.h"

#include <cstring>

FloatBreakdown FloatBitsAlgo::analyze(float value)
{
    static_assert(sizeof(float) == sizeof(std::uint32_t), "IEEE-754 float expected");

    FloatBreakdown result;
    std::memcpy(&result.bits, &value, sizeof(result.bits));

    result.sign = result.bits >> 31;
    result.exponent = (result.bits >> kMantissaBits) & 0xffu;
    result.mantissa = result.bits & 0x7fffffu;

    result.bits_string = toBinaryString(result.bits, kBitsTotal);
    result.sign_bits = toBinaryString(result.sign, kSignBits);
    result.exponent_bits = toBinaryString(result.exponent, kExponentBits);
    result.mantissa_bits = toBinaryString(result.mantissa, kMantissaBits);

    const float fraction = static_cast<float>(result.mantissa) / (1u << kMantissaBits);
    if (result.exponent == 0) {
        if (result.mantissa == 0) {
            result.kind = FloatBreakdown::Kind::Zero;
        } else {
            result.kind = FloatBreakdown::Kind::Subnormal;
            result.unbiased_exponent = 1 - kExponentBias;
            result.normalized_mantissa = fraction;
        }
    } else if (result.exponent == 0xffu) {
        result.kind = result.mantissa == 0 ? FloatBreakdown::Kind::Infinity
                                           : FloatBreakdown::Kind::NaN;
    } else {
        result.kind = FloatBreakdown::Kind::Normal;
        result.unbiased_exponent = static_cast<int>(result.exponent) - kExponentBias;
        result.normalized_mantissa = 1.0f + fraction;
    }

    std::memcpy(&result.reconstructed, &result.bits, sizeof(result.reconstructed));
    return result;
}

std::string FloatBitsAlgo::toBinaryString(std::uint32_t value, int width)
{
    std::string result(static_cast<std::size_t>(width), '0');
    for (int bit = width - 1; bit >= 0; --bit) {
        result[static_cast<std::size_t>(width - 1 - bit)] = ((value >> bit) & 1u) ? '1' : '0';
    }
    return result;
}
