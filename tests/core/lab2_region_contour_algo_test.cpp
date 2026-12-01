#include <catch2/catch_approx.hpp>
#include <catch2/catch_test_macros.hpp>

#include "core/labs/lab2/RegionContourAlgo.h"

#include <algorithm>
#include <cmath>
#include <limits>
#include <QString>

namespace {
const RegionBand *bandAtY(const QVector<RegionBand> &bands, double y)
{
    for (const RegionBand &band : bands) {
        for (int i = 0; i < band.upper.size(); ++i) {
            if (std::abs(band.upper.at(i).y() - y) < 1e-9) {
                return &band;
            }
        }
    }
    return nullptr;
}

double boundaryX(const RegionBand &band, double y, bool upper)
{
    const QVector<QPointF> &points = upper ? band.upper : band.lower;
    for (const QPointF &point : points) {
        if (std::abs(point.y() - y) < 1e-9) {
            return point.x();
        }
    }
    return std::numeric_limits<double>::quiet_NaN();
}
} // namespace

TEST_CASE("RegionContourAlgo scans a disk row and refines boundaries", "[lab2]") {
    RegionScanRequest request;
    request.expression = QStringLiteral("x^2 + y^2 <= 1");
    request.xMin = -2.0;
    request.xMax = 2.0;
    request.yMin = -2.0;
    request.yMax = 2.0;
    request.rows = 21;
    request.columns = 21; // 0 попадёт точно в строку сканирования

    const RegionScanResult scanResult = RegionContourAlgo::scan(request);

    REQUIRE_FALSE(scanResult.bands.isEmpty());
    const RegionBand *band = bandAtY(scanResult.bands, 0.0);
    REQUIRE(band != nullptr);
    REQUIRE(band->upper.size() == band->lower.size());
    REQUIRE(boundaryX(*band, 0.0, true) == Catch::Approx(1.0).margin(0.02));
    REQUIRE(boundaryX(*band, 0.0, false) == Catch::Approx(-1.0).margin(0.02));
}

TEST_CASE("RegionContourAlgo keeps disjoint parts of a region separate", "[lab2]") {
    RegionScanRequest request;
    request.expression = QStringLiteral("abs(x) > 1 && abs(y) < 1");
    request.xMin = -3.0;
    request.xMax = 3.0;
    request.yMin = -3.0;
    request.yMax = 3.0;
    request.rows = 31;
    request.columns = 31;

    const RegionScanResult scanResult = RegionContourAlgo::scan(request);

    REQUIRE(scanResult.bands.size() >= 2);
    const RegionBand *band = bandAtY(scanResult.bands, 0.0);
    REQUIRE(band != nullptr);
    REQUIRE(boundaryX(*band, 0.0, true) == Catch::Approx(3.0).margin(0.02));
}

TEST_CASE("RegionContourAlgo ignores invalid requests and non-finite expressions", "[lab2]") {
    RegionScanRequest request;
    request.expression = QStringLiteral("1/0");
    REQUIRE(RegionContourAlgo::scan(request).bands.isEmpty());

    request.expression = QStringLiteral("x > 0");
    request.xMin = 5.0;
    request.xMax = -5.0;
    REQUIRE(RegionContourAlgo::scan(request).bands.isEmpty());
}

TEST_CASE("RegionContourAlgo detects strict comparison for dashed borders", "[lab2]") {
    REQUIRE(RegionContourAlgo::hasStrictBoundary(QStringLiteral("x > 1")));
    REQUIRE(RegionContourAlgo::hasStrictBoundary(QStringLiteral("y < x^2")));
    REQUIRE_FALSE(RegionContourAlgo::hasStrictBoundary(QStringLiteral("x^2 + y^2 <= 1")));
    REQUIRE_FALSE(RegionContourAlgo::hasStrictBoundary(QStringLiteral("x >= 0 && y <= 1")));
}
