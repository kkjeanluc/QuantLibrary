#pragma once
#include "Calendar.h"
#include <vector>
#include "BusinessDayConvention.h"
#include "Period.h"

namespace Quant
{
    enum class DateGenerationRule
    {
        Forward,
        Backward
    };
    class Schedule
    {
    public:
        Schedule(const Date& startDate,
            const Date& endDate,
            const Period& tenor,
            const Calendar& calendar,
            BusinessDayConvention convention,
            DateGenerationRule rule,
            bool endOfMonth = false);
        const std::vector<Date>& dates() const;
        const std::vector<Date>& unadjustedDates() const;
        
        std::size_t size() const;
    private:
        std::vector<Date> dates_;
        std::vector<Date> unadjustedDates_;
    };
}
