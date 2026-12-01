#include <catch2/catch_approx.hpp>
#include <catch2/catch_test_macros.hpp>

#include "core/labs/lab3/PiecewiseAlgo.h"

#include <algorithm>
#include <cmath>

namespace {
bool hasRow(const PiecewiseEvaluation &result, double x, const QString &kind)
{
    return std::any_of(result.rows.begin(), result.rows.end(), [x, kind](const PiecewiseTableRow &row) {
        return std::abs(row.x - x) < 1e-6 && row.kind == kind;
    });
}
} // namespace

TEST_CASE("PiecewiseAlgo samples a configurable progression and adds boundary rows", "[lab3]") {
    const QStringList expressions = QStringList() << QStringLiteral("pi*sin(x)")
                                                  << QStringLiteral("pi-abs(x)")
                                                  << QStringLiteral("pi*sin(x)^3");
    const QVector<PiecewiseRange> ranges = {
        { -4.0, -2.0 }, { -2.0, 2.0 }, { 2.0, 4.0 }
    };

    const PiecewiseEvaluation result = PiecewiseAlgo::evaluate(expressions, ranges, 100);

    REQUIRE(result.error.isEmpty());
    // 100 точек прогрессии плюс 6 отдельных граничных точек (по две на стык).
    REQUIRE(result.rows.size() == 106);
    REQUIRE(result.segments.size() == 3);
    REQUIRE_FALSE(result.segments[0].isEmpty());
    REQUIRE_FALSE(result.segments[1].isEmpty());
    REQUIRE_FALSE(result.segments[2].isEmpty());

    REQUIRE(hasRow(result, -4.0, QStringLiteral("boundary")));
    REQUIRE(hasRow(result, -2.0, QStringLiteral("boundary")));
    REQUIRE(hasRow(result, 2.0, QStringLiteral("boundary")));
    REQUIRE(hasRow(result, 4.0, QStringLiteral("boundary")));

    const double firstX = result.rows.first().x;
    const double lastX = result.rows.at(99).x;
    REQUIRE(firstX == Catch::Approx(-4.0));
    REQUIRE(lastX == Catch::Approx(4.0));
    REQUIRE(result.rows.at(1).x - firstX == Catch::Approx(8.0 / 99.0));
}

TEST_CASE("PiecewiseAlgo marks undefined points instead of failing the whole table", "[lab3]") {
    const QStringList expressions = QStringList() << QStringLiteral("1")
                                                  << QStringLiteral("1/(x-1)")
                                                  << QStringLiteral("x");
    const QVector<PiecewiseRange> ranges = {
        { -1.0, 1.0 }, { 1.0, 3.0 }, { 3.0, 5.0 }
    };

    // Шаг 0.25 точно представим в double, поэтому x = 1 попадёт в прогрессию.
    const PiecewiseEvaluation result = PiecewiseAlgo::evaluate(expressions, ranges, 25);

    REQUIRE(result.error.isEmpty());
    REQUIRE(result.rows.size() == 31);

    int undefinedCount = 0;
    for (const PiecewiseTableRow &row : result.rows) {
        if (row.kind == QStringLiteral("undefined")) {
            ++undefinedCount;
            REQUIRE_FALSE(row.defined);
            REQUIRE(row.note.contains(QStringLiteral("не определено")));
        }
    }
    REQUIRE(undefinedCount >= 1); // точка прогрессии x = 1 попала на стык участков
    REQUIRE(hasRow(result, 1.0, QStringLiteral("undefined")));

    // Отдельная граничная точка на том же стыке сохраняет тип boundary, но
    // помечает неопределённость в примечании.
    const bool undefinedBoundary = std::any_of(
        result.rows.begin(), result.rows.end(), [](const PiecewiseTableRow &row) {
            return std::abs(row.x - 1.0) < 1e-6
                && row.kind == QStringLiteral("boundary")
                && row.note.contains(QStringLiteral("не определено"));
        });
    REQUIRE(undefinedBoundary);

    double value = 0.0;
    QString error;
    REQUIRE_FALSE(PiecewiseAlgo::evaluateAt(QStringLiteral("1/0"), 0.0, value, &error));
    REQUIRE_FALSE(error.isEmpty());
}
