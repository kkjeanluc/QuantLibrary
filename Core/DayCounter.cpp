
#include "DayCounter.h"
#include <stdexcept>

namespace Quant
{
    double DayCounter::actual360(
        const Date& startDate,
        const Date& endDate) const
    {
        if (endDate < startDate)
        {
            throw std::invalid_argument(
                "endDate must be >= startDate");
        }

        const int days = endDate - startDate;

        return static_cast<double>(days) / 360.0;
    }

    double DayCounter::actual365(
        const Date& startDate,
        const Date& endDate) const
    {
        if (endDate < startDate)
        {
            throw std::invalid_argument(
                "endDate must be >= startDate");
        }

        const int days = endDate - startDate;

        return static_cast<double>(days) / 365.0;
    }
    double DayCounter::yearFraction(
        const Date& startDate,
        const Date& endDate,
        DayCountConvention convention) const
    {
        switch (convention)
        {
        case DayCountConvention::Actual360:
            return actual360(startDate, endDate);

        case DayCountConvention::Actual365:
            return actual365(startDate, endDate);
        }

        throw std::invalid_argument("Unknown day count convention.");
    }
}
