#include <catch2/catch_test_macros.hpp>
#include <catch2/catch_approx.hpp>

#include "core/parser/ParserService.h"

#include <QVariantMap>
#include <cmath>

TEST_CASE("ParserService evaluates expressions", "[parser]") {
    ParserService parser;
    bool ok = false;
    QString error;

    const double value = parser.eval("sin(pi/2)+1", QVariantMap{}, ok, error);
    REQUIRE(ok);
    REQUIRE(error.isEmpty());
    REQUIRE(value == Catch::Approx(2.0));
}

TEST_CASE("ParserService supports variables and constants", "[parser]") {
    ParserService parser;
    bool ok = false;
    QString error;
    QVariantMap vars;
    vars.insert("x", 2.0);

    const double value = parser.eval("x*pi + e", vars, ok, error);
    REQUIRE(ok);
    REQUIRE(error.isEmpty());
    REQUIRE(value == Catch::Approx(2.0 * 3.14159265358979323846 + 2.71828182845904523536));
}

TEST_CASE("ParserService reports parse errors", "[parser]") {
    ParserService parser;
    bool ok = true;
    QString error;

    const double value = parser.eval("sin(", QVariantMap{}, ok, error);
    REQUIRE_FALSE(ok);
    REQUIRE_FALSE(error.isEmpty());
    REQUIRE(std::isnan(value));
}

TEST_CASE("ParserService rejects invalid variable values", "[parser]") {
    ParserService parser;
    bool ok = true;
    QString error;
    QVariantMap vars;
    vars.insert("x", "abc");

    const double value = parser.eval("x+1", vars, ok, error);
    REQUIRE_FALSE(ok);
    REQUIRE(error.contains("not a number"));
    REQUIRE(std::isnan(value));
}

TEST_CASE("ParserService supports logical operators and ternary expressions", "[parser]") {
    ParserService parser;
    bool ok = false;
    QString error;
    QVariantMap vars;
    vars.insert("x", 0.5);

    REQUIRE(parser.eval("x >= 0 && x <= 1", vars, ok, error) == Catch::Approx(1.0));
    REQUIRE(ok);
    REQUIRE(parser.eval("x < 0 || x > 1", vars, ok, error) == Catch::Approx(0.0));
    REQUIRE(ok);
    REQUIRE(parser.eval("!(x > 1)", vars, ok, error) == Catch::Approx(1.0));
    REQUIRE(ok);
    REQUIRE(parser.eval("x > 0 ? 7 : 3", vars, ok, error) == Catch::Approx(7.0));
    REQUIRE(ok);

    vars["x"] = -0.5;
    REQUIRE(parser.eval("x > 0 ? 7 : 3", vars, ok, error) == Catch::Approx(3.0));
    REQUIRE(ok);
    REQUIRE(parser.eval("x >= 0 && !(x > 0)", vars, ok, error) == Catch::Approx(0.0));
    REQUIRE(ok);
}
