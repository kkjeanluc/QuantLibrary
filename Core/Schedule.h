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
            DateGenerationRule rule=DateGenerationRule::Forward,
            bool endOfMonth = false);
        const std::vector<Date>& adjustedDates() const;
        const std::vector<Date>& unadjustedDates() const;
        const std::size_t numberOfCoupons() const;
        bool findDate(const Date& date) const;
        
        
        std::size_t size() const;
    private:
        std::vector<Date> adjustedDates_;
        std::vector<Date> unadjustedDates_;
    };
}
