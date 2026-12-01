#include <catch2/catch_test_macros.hpp>

#include "core/labs/lab4/RadixConversionAlgo.h"

TEST_CASE("RadixConversionAlgo converts by repeated division", "[lab4]") {
    REQUIRE(RadixConversionAlgo::convert(0, 2) == QStringLiteral("0"));
    REQUIRE(RadixConversionAlgo::convert(255, 2) == QStringLiteral("11111111"));
    REQUIRE(RadixConversionAlgo::convert(255, 8) == QStringLiteral("377"));
    REQUIRE(RadixConversionAlgo::convert(255, 10) == QStringLiteral("255"));
    REQUIRE(RadixConversionAlgo::convert(255, 16) == QStringLiteral("FF"));
    REQUIRE(RadixConversionAlgo::convert(0xffffffffull, 16) == QStringLiteral("FFFFFFFF"));
    REQUIRE(RadixConversionAlgo::convert(0xffffffffull, 2).size() == 32);
}

TEST_CASE("RadixConversionAlgo rejects unsupported bases", "[lab4]") {
    REQUIRE_FALSE(RadixConversionAlgo::isSupportedBase(3));
    REQUIRE(RadixConversionAlgo::convert(10, 3).isEmpty());
}
