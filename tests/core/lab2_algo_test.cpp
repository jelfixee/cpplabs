#include <catch2/catch_test_macros.hpp>

#include "core/labs/lab2/Lab2Algo.h"

TEST_CASE("Lab2Algo checks the square and the lower-right quarter disk", "[lab2]") {
    REQUIRE(Lab2Algo::isInside(0.5, 0.5));   // квадрат
    REQUIRE(Lab2Algo::isInside(0.0, 0.0));   // общая граница
    REQUIRE(Lab2Algo::isInside(1.0, 1.0));   // угол квадрата
    REQUIRE(Lab2Algo::isInside(0.6, -0.6));  // четверть круга

    REQUIRE_FALSE(Lab2Algo::isInside(2.0, 0.0));
    REQUIRE_FALSE(Lab2Algo::isInside(-0.1, 0.5));
    REQUIRE_FALSE(Lab2Algo::isInside(0.5, 1.1));
    REQUIRE_FALSE(Lab2Algo::isInside(-0.5, -0.5));
}
