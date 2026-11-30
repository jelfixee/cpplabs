#pragma once

#include <QString>

#include <cstdint>
#include <string>

struct DoubleBreakdown
{
    std::uint64_t bits = 0;
    std::uint64_t sign = 0;        // 1 bit
    std::uint64_t exponent = 0;    // 11 bits, biased
    std::uint64_t mantissa = 0;    // 52 bits

    int unbiased_exponent = 0;
    double normalized_mantissa = 0.0;
    double reconstructed = 0.0;

    std::string bits_string;
    std::string sign_bits;
    std::string exponent_bits;
    std::string mantissa_bits;

    enum class Kind { Zero, Subnormal, Normal, Infinity, NaN };
    Kind kind = Kind::Zero;
};

class DoubleBuildAlgo
{
public:
    static constexpr int kSignBits = 1;
    static constexpr int kExponentBits = 11;
    static constexpr int kMantissaBits = 52;
    static constexpr int kBitsTotal = 64;
    static constexpr int kExponentBias = 1023;

    static std::uint64_t buildDouble(std::uint64_t sign, std::uint64_t intPart,
                                     std::uint64_t fractPart, int digitsCount);
    static QString bitsString(std::uint64_t bits);
    static DoubleBreakdown analyze(std::uint64_t bits);

private:
    static std::string toBinaryString(std::uint64_t value, int width);
    static std::uint64_t encodeFromDouble(double value);
};
