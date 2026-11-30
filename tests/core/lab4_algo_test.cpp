#include <catch2/catch_approx.hpp>
#include <catch2/catch_test_macros.hpp>

#include "core/labs/lab4/AsciiCategoryAlgo.h"
#include "core/labs/lab4/FloatBitsAlgo.h"
#include "core/labs/lab4/HexWidthAlgo.h"

#include <cmath>
#include <limits>

TEST_CASE("Lab4Algo counts 16-bit hex digits in int", "[lab4]") {
    REQUIRE(HexWidthAlgo::hexWidth() == 8);
}

TEST_CASE("Lab4Algo splits 2.35 into IEEE-754 fields", "[lab4]") {
    const FloatBreakdown info = FloatBitsAlgo::analyze(2.35f);

    REQUIRE(info.bits == 0x40166666u);
    REQUIRE(info.bits_string == "01000000000101100110011001100110");
    REQUIRE(info.sign == 0u);
    REQUIRE(info.sign_bits == "0");
    REQUIRE(info.exponent == 128u);
    REQUIRE(info.exponent_bits == "10000000");
    REQUIRE(info.unbiased_exponent == 1);
    REQUIRE(info.mantissa == 1468006u);
    REQUIRE(info.mantissa_bits == "00101100110011001100110");
    REQUIRE(info.normalized_mantissa == Catch::Approx(1.175f).margin(1e-6));
    REQUIRE(info.reconstructed == 2.35f);
    REQUIRE(info.kind == FloatBreakdown::Kind::Normal);
}

TEST_CASE("Lab4Algo handles sign and special float values", "[lab4]") {
    REQUIRE(FloatBitsAlgo::analyze(-2.35f).sign == 1u);

    const FloatBreakdown zero = FloatBitsAlgo::analyze(0.0f);
    REQUIRE(zero.kind == FloatBreakdown::Kind::Zero);
    REQUIRE(zero.bits == 0u);

    const FloatBreakdown subnormal = FloatBitsAlgo::analyze(std::numeric_limits<float>::denorm_min());
    REQUIRE(subnormal.kind == FloatBreakdown::Kind::Subnormal);
    REQUIRE(subnormal.unbiased_exponent == -126);
    REQUIRE(subnormal.mantissa == 1u);

    REQUIRE(FloatBitsAlgo::analyze(std::numeric_limits<float>::infinity()).kind
            == FloatBreakdown::Kind::Infinity);
    REQUIRE(FloatBitsAlgo::analyze(std::numeric_limits<float>::quiet_NaN()).kind
            == FloatBreakdown::Kind::NaN);
}

TEST_CASE("Lab4Algo classifies ASCII symbols by high bits", "[lab4]") {
    REQUIRE_FALSE(AsciiCategoryAlgo::isControlOrDel(QChar(u'A')));
    REQUIRE_FALSE(AsciiCategoryAlgo::isControlOrDel(QChar(u'0')));
    REQUIRE(AsciiCategoryAlgo::isControlOrDel(QChar(u'\n')));
    REQUIRE(AsciiCategoryAlgo::isControlOrDel(QChar(char16_t(0x7f))));
    REQUIRE(AsciiCategoryAlgo::bitsString(QChar(u'A')) == QStringLiteral("01000001"));
    REQUIRE(AsciiCategoryAlgo::bitsString(QChar(char16_t(0x7f))) == QStringLiteral("01111111"));
    REQUIRE_FALSE(AsciiCategoryAlgo::isAscii(QChar(u'я')));
}
