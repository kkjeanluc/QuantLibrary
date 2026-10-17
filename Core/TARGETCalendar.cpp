#include "TARGETCalendar.h"
namespace Quant 
{
	bool TARGETCalendar::isHoliday(const Date& date) const
	{
        Date easter = Date::easterSunday(date.year());

        return date.day() == 1 && date.month() == 1 ||   // New Year's Day
            (date == easter + 1 - 3) ||                // Good Friday
           ( date == easter + 1) ||                    // Easter Monday
            (date.day() == 1 && date.month() == 5) ||  // Labour Day
            (date.day() == 25 && date.month() == 12) || // Christmas
           ( date.day() == 26 && date.month() == 12);   // Boxing Day
    }

    
}