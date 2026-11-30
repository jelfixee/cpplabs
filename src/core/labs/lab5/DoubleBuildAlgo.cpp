#include "DoubleBuildAlgo.h"

#include <cmath>
#include <cstring>

#include <limits>

namespace {
double pow10_int(int digits)
{
    double result = 1.0;
    for (int i = 0; i < digits; ++i) {
        result *= 10.0;
    }
    return result;
}
} // namespace

std::uint64_t DoubleBuildAlgo::buildDouble(std::uint64_t sign, std::uint64_t intPart,
                                           std::uint64_t fractPart, int digitsCount)
{
    double value = static_cast<double>(intPart);
    if (digitsCount > 0) {
        value += static_cast<double>(fractPart) / pow10_int(digitsCount);
    }
    if (sign != 0) {
        value = -value;
    }
    return encodeFromDouble(value);
}

QString DoubleBuildAlgo::bitsString(std::uint64_t bits)
{
    return QString::fromStdString(toBinaryString(bits, kBitsTotal));
}

DoubleBreakdown DoubleBuildAlgo::analyze(std::uint64_t bits)
{
    DoubleBreakdown result;
    result.bits = bits;
    result.sign = (bits >> 63) & 0x1u;
    result.exponent = (bits >> kMantissaBits) & 0x7ffu;
    result.mantissa = bits & ((std::uint64_t{1} << kMantissaBits) - 1u);

    result.bits_string = toBinaryString(result.bits, kBitsTotal);
    result.sign_bits = toBinaryString(result.sign, kSignBits);
    result.exponent_bits = toBinaryString(result.exponent, kExponentBits);
    result.mantissa_bits = toBinaryString(result.mantissa, kMantissaBits);

    const double fraction =
        static_cast<double>(result.mantissa) / static_cast<double>(std::uint64_t{1} << kMantissaBits);

    if (result.exponent == 0) {
        if (result.mantissa == 0) {
            result.kind = DoubleBreakdown::Kind::Zero;
            result.unbiased_exponent = 0;
            result.normalized_mantissa = 0.0;
        } else {
            result.kind = DoubleBreakdown::Kind::Subnormal;
            result.unbiased_exponent = 1 - kExponentBias;
            result.normalized_mantissa = fraction;
        }
    } else if (result.exponent == 0x7ffu) {
        result.kind = result.mantissa == 0 ? DoubleBreakdown::Kind::Infinity
                                           : DoubleBreakdown::Kind::NaN;
        result.unbiased_exponent = 1024;
        result.normalized_mantissa = fraction;
    } else {
        result.kind = DoubleBreakdown::Kind::Normal;
        result.unbiased_exponent = static_cast<int>(result.exponent) - kExponentBias;
        result.normalized_mantissa = 1.0 + fraction;
    }

    std::memcpy(&result.reconstructed, &result.bits, sizeof(result.reconstructed));
    return result;
}

std::string DoubleBuildAlgo::toBinaryString(std::uint64_t value, int width)
{
    std::string result(static_cast<std::size_t>(width), '0');
    for (int bit = width - 1; bit >= 0; --bit) {
        const std::uint64_t mask = std::uint64_t{1} << bit;
        result[static_cast<std::size_t>(width - 1 - bit)] = (value & mask) ? '1' : '0';
    }
    return result;
}

std::uint64_t DoubleBuildAlgo::encodeFromDouble(double value)
{
    // Manual IEEE-754 double encoding: sign, exponent, mantissa.
    std::uint64_t sign = std::signbit(value) ? 1u : 0u;
    double absValue = std::abs(value);

    if (std::isnan(absValue)) {
        return (sign << 63) | (std::uint64_t{0x7ff} << kMantissaBits) | 1u;
    }
    if (std::isinf(absValue)) {
        return (sign << 63) | (std::uint64_t{0x7ff} << kMantissaBits);
    }
    if (absValue == 0.0) {
        return sign << 63;
    }

    int exp = 0;
    double mant = std::frexp(absValue, &exp); // absValue = mant * 2^exp, mant in [0.5, 1)
    // Normalize to [1, 2): absValue = (mant * 2) * 2^(exp - 1)
    int unbiased = exp - 1;
    double normalized = mant * 2.0;
    int biased = unbiased + kExponentBias;

    std::uint64_t mantissaBits = 0;
    if (biased <= 0) {
        // Subnormal: value = mantissa / 2^52 * 2^(1-bias)
        const double scale = std::ldexp(1.0, kMantissaBits - (1 - kExponentBias));
        mantissaBits = static_cast<std::uint64_t>(std::llround(absValue * scale));
        biased = 0;
        if (mantissaBits == 0) {
            return sign << 63;
        }
        mantissaBits &= (std::uint64_t{1} << kMantissaBits) - 1u;
    } else if (biased >= 0x7ff) {
        // Overflow -> infinity
        return (sign << 63) | (std::uint64_t{0x7ff} << kMantissaBits);
    } else {
        double fraction = normalized - 1.0; // [0, 1)
        const double scale = static_cast<double>(std::uint64_t{1} << kMantissaBits);
        mantissaBits = static_cast<std::uint64_t>(std::llround(fraction * scale));
        if (mantissaBits == (std::uint64_t{1} << kMantissaBits)) {
            // Rounding overflowed mantissa
            mantissaBits = 0;
            ++biased;
            if (biased >= 0x7ff) {
                return (sign << 63) | (std::uint64_t{0x7ff} << kMantissaBits);
            }
        }
    }

    return (sign << 63)
         | (static_cast<std::uint64_t>(biased & 0x7ff) << kMantissaBits)
         | (mantissaBits & ((std::uint64_t{1} << kMantissaBits) - 1u));
}
