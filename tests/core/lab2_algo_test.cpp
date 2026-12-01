#include <catch2/catch_test_macros.hpp>

#include "core/labs/lab2/Lab2Algo.h"

#include <QString>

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

TEST_CASE("Lab2Algo evaluates a logical region expression", "[lab2]") {
    bool inside = false;
    QString error;

    const QString expression = QStringLiteral("x^2 + y^2 <= 1 || x >= 0");
    REQUIRE(Lab2Algo::evaluateExpression(expression, 0.5, 0.5, inside, error));
    REQUIRE(error.isEmpty());
    REQUIRE(inside);

    REQUIRE(Lab2Algo::evaluateExpression(expression, -1.2, 0.0, inside, error));
    REQUIRE_FALSE(inside);

    REQUIRE(Lab2Algo::evaluateExpression(QStringLiteral("x >= 0 && !(y > 0)"),
                                         0.5, -0.5, inside, error));
    REQUIRE(inside);

    REQUIRE(Lab2Algo::evaluateExpression(QStringLiteral("x > 0 ? 1 : 0"),
                                         1.0, 0.0, inside, error));
    REQUIRE(inside);

    REQUIRE_FALSE(Lab2Algo::evaluateExpression(QStringLiteral("x +"), 0.0, 0.0,
                                               inside, error));
    REQUIRE_FALSE(error.isEmpty());
}

TEST_CASE("Lab2Algo evaluates strict boundary expressions", "[lab2]") {
    bool inside = false;
    QString error;

    const QString expression = QStringLiteral("x^2 + y^2 <= 1 && x > 0");
    REQUIRE(Lab2Algo::evaluateExpression(expression, 0.5, 0.5, inside, error));
    REQUIRE(inside);
    REQUIRE(Lab2Algo::evaluateExpression(expression, -0.5, 0.5, inside, error));
    REQUIRE_FALSE(inside);
}
