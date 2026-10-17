#include "FranceCalendar.h"
#include "FixedHoliday.h"
#include <vector>
namespace Quant
{
    bool FranceCalendar::isFixedHoliday(const Date& date) const
    {
        static const std::vector<FixedHoliday> holidays =
        {
            {1, 1},
            {5, 1},
            {5, 8},
            {7, 14},
            {8, 15},
            {11, 1},
            {11, 11},
            {12, 25}
        };

        for (const auto& holiday : holidays)
        {
            if (date.month() == holiday.month &&
                date.day() == holiday.day)
            {
                return true;
            }
        }

        return false;
    }
    bool FranceCalendar::isHoliday(const Date& date) const
    {
        if (FranceCalendar::isFixedHoliday(date))
            return true;

        Date easter = Date::easterSunday(date.year());

        return date == easter + 1 ||
            date == easter + 39 ||
            date == easter + 50;
    }
}