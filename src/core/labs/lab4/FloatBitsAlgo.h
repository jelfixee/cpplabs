#pragma once

#include <cstdint>
#include <string>

struct FloatBreakdown
{
    std::uint32_t bits = 0;
    std::uint32_t sign = 0;           // знаковый бит
    std::uint32_t exponent = 0;       // смещённая экспонента (8 бит)
    std::uint32_t mantissa = 0;       // поле мантиссы (23 бита)
    int unbiased_exponent = 0;        // экспонента без смещения
    float normalized_mantissa = 0.0f; // 1.f для нормализованных чисел
    float reconstructed = 0.0f;       // число, собранное обратно из битов

    std::string bits_string;      // все 32 бита, от старшего к младшему
    std::string sign_bits;        // 1 бит
    std::string exponent_bits;    // 8 бит
    std::string mantissa_bits;    // 23 бита

    enum class Kind { Zero, Subnormal, Normal, Infinity, NaN };
    Kind kind = Kind::Zero;
};

class FloatBitsAlgo
{
public:
    static constexpr int kSignBits = 1;
    static constexpr int kExponentBits = 8;
    static constexpr int kMantissaBits = 23;
    static constexpr int kBitsTotal = 32;
    static constexpr int kExponentBias = 127;

    static FloatBreakdown analyze(float value);

private:
    static std::string toBinaryString(std::uint32_t value, int width);
};
