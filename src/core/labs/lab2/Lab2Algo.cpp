#include "Lab2Algo.h"

bool Lab2Algo::isInside(double x, double y)
{
    const bool inSquare = 0.0 <= x && x <= 1.0 && 0.0 <= y && y <= 1.0;
    const bool inQuarterDisk = x >= 0.0 && y <= 0.0 && x * x + y * y <= 1.0;
    return inSquare || inQuarterDisk;
}
