#include <catch2/catch_test_macros.hpp>

#include "core/validation/ValidatorService.h"

TEST_CASE("ValidatorService validateNotEmpty", "[validator]") {
    ValidatorService v;
    REQUIRE_FALSE(v.validateNotEmpty("").isEmpty());
    REQUIRE_FALSE(v.validateNotEmpty("   ").isEmpty());
    REQUIRE(v.validateNotEmpty("ok").isEmpty());
}

TEST_CASE("ValidatorService validateNumber", "[validator]") {
    ValidatorService v;
    REQUIRE(v.validateNumber("42").isEmpty());
    REQUIRE(v.validateNumber("-3.5").isEmpty());
    REQUIRE_FALSE(v.validateNumber("abc").isEmpty());
    REQUIRE_FALSE(v.validateNumber("").isEmpty());
}

TEST_CASE("ValidatorService validateRange", "[validator]") {
    ValidatorService v;
    REQUIRE(v.validateRange("5", 0, 10).isEmpty());
    REQUIRE_FALSE(v.validateRange("-1", 0, 10).isEmpty());
    REQUIRE_FALSE(v.validateRange("11", 0, 10).isEmpty());
    REQUIRE_FALSE(v.validateRange("abc", 0, 10).isEmpty());
    REQUIRE_FALSE(v.validateRange("1", 10, 0).isEmpty());
}

TEST_CASE("ValidatorService validateExpression", "[validator]") {
    ValidatorService v;
    REQUIRE(v.validateExpression("sin(pi/2)+1").isEmpty());
    REQUIRE_FALSE(v.validateExpression("sin(").isEmpty());
    REQUIRE_FALSE(v.validateExpression("").isEmpty());
}

TEST_CASE("ValidatorService validateFunction", "[validator]") {
    ValidatorService v;
    REQUIRE(v.validateFunction("sin(x)", 1.0).isEmpty());
    REQUIRE_FALSE(v.validateFunction("sin(", 1.0).isEmpty());
    REQUIRE_FALSE(v.validateFunction("", 1.0).isEmpty());
}
