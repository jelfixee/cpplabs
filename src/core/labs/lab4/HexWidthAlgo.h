#pragma once

#include <QVariantMap>

class HexWidthAlgo
{
public:
    // Сколько 16-ричных разрядов (по 4 бита) помещается в int.
    static int hexWidth();

    // Представление Maximum 32-битного значения в разных системах счисления.
    static QVariantMap radixValues();
};
