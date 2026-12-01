#include "RadixConversionAlgo.h"

#include <QChar>

namespace {
constexpr QChar kDigits[] = {
    QChar(u'0'), QChar(u'1'), QChar(u'2'), QChar(u'3'),
    QChar(u'4'), QChar(u'5'), QChar(u'6'), QChar(u'7'),
    QChar(u'8'), QChar(u'9'), QChar(u'A'), QChar(u'B'),
    QChar(u'C'), QChar(u'D'), QChar(u'E'), QChar(u'F')
};
} // namespace

bool RadixConversionAlgo::isSupportedBase(int base)
{
    return base == 2 || base == 8 || base == 10 || base == 16;
}

QString RadixConversionAlgo::convert(std::uint64_t value, int base)
{
    if (!isSupportedBase(base)) {
        return {};
    }
    if (value == 0) {
        return QStringLiteral("0");
    }

    QString result;
    std::uint64_t number = value;
    while (number > 0) {
        const int remainder = static_cast<int>(number % static_cast<std::uint64_t>(base));
        result.prepend(kDigits[remainder]);
        number /= static_cast<std::uint64_t>(base);
    }
    return result;
}
