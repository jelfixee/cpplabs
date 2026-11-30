#include <catch2/catch_approx.hpp>
#include <catch2/catch_test_macros.hpp>

#include "core/labs/lab1/Lab1Algo.h"

#include <cmath>
#include <limits>

namespace {
constexpr double kPi = 3.14159265358979323846;
}

TEST_CASE("Lab1Algo evaluates expressions in radians and degrees", "[lab1]") {
    REQUIRE(Lab1Algo::evalFunction(QStringLiteral("sin(x)"), kPi / 2.0, false)
            == Catch::Approx(1.0));
    REQUIRE(Lab1Algo::evalFunction(QStringLiteral("sin(x)"), 90.0, true)
            == Catch::Approx(1.0));
    REQUIRE(std::isnan(Lab1Algo::evalFunction(QStringLiteral("sin("), 1.0, false)));
}

TEST_CASE("Lab1Algo compares values with epsilon", "[lab1]") {
    REQUIRE(Lab1Algo::compareValues(1.0, 1.0 + 1e-12));
    REQUIRE_FALSE(Lab1Algo::compareValues(1.0, 1.0 + 1e-6));
    REQUIRE_FALSE(Lab1Algo::compareValues(std::numeric_limits<double>::quiet_NaN(), 0.0));
}

TEST_CASE("Lab1Algo samples functions and skips non-finite values", "[lab1]") {
    const auto points = Lab1Algo::sampleFunction(QStringLiteral("sin(x)"), -kPi, kPi, 5, false);
    REQUIRE(points.size() == 5);
    REQUIRE(points.first().x() == Catch::Approx(-kPi));
    REQUIRE(points.last().x() == Catch::Approx(kPi));
    REQUIRE(points.first().y() == Catch::Approx(0.0).margin(1e-12));
    REQUIRE(points[2].y() == Catch::Approx(0.0).margin(1e-12));

    const auto degreePoints = Lab1Algo::sampleFunction(QStringLiteral("sin(x)"), -90.0, 90.0, 3, true);
    REQUIRE(degreePoints.size() == 3);
    REQUIRE(degreePoints.first().y() == Catch::Approx(-1.0));
    REQUIRE(degreePoints.last().y() == Catch::Approx(1.0));

    const auto invalid = Lab1Algo::sampleFunction(QStringLiteral("sin("), -1.0, 1.0, 10, false);
    REQUIRE(invalid.isEmpty());

    const auto singular = Lab1Algo::sampleFunction(QStringLiteral("1/x"), -1.0, 1.0, 3, false);
    REQUIRE(singular.size() == 2);
}
