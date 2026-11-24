#include "Schedule.h"
#include <stdexcept>
#include <algorithm>

namespace Quant
{
    Schedule::Schedule(
        const Date& startDate,
        const Date& endDate,
        const Period& tenor,
        const Calendar& calendar,
        BusinessDayConvention convention,
        DateGenerationRule rule,
        bool endOfMonth )
    {
        if (endDate < startDate)
            throw std::invalid_argument(
                "endDate must be >= startDate");

        if (tenor.length() <= 0)
            throw std::invalid_argument(
                "tenor must be positive");

       
        if (rule == DateGenerationRule::Forward)
        {
            unadjustedDates_.push_back(startDate);
            Date currentDate = startDate;

            while (true)
            {
                Date nextDate = currentDate.addPeriod(tenor);

                if (endOfMonth && startDate.isEndOfMonth())
                {
                    nextDate = nextDate.endOfMonth();
                }

                if (!(nextDate < endDate))
                    break;

                unadjustedDates_.push_back(nextDate);
                currentDate = nextDate;
            }

            if (!(unadjustedDates_.back() == endDate))
            {
                unadjustedDates_.push_back(endDate);
            }
        }
        else
        {
            unadjustedDates_.push_back(endDate);
            Date currentDate = endDate;

            while (true)
            {
                Date previousDate = currentDate.withdrawPeriod(tenor);

                if (endOfMonth && endDate.isEndOfMonth())
                {
                    previousDate = previousDate.endOfMonth();
                }

                if (!(startDate < previousDate))
                    break;

                unadjustedDates_.push_back(previousDate);
                currentDate = previousDate;
            }

            if (!(unadjustedDates_.back() == startDate))
            {
                unadjustedDates_.push_back(startDate);
            }

            std::reverse(
                unadjustedDates_.begin(),
                unadjustedDates_.end());
        }
     
        for (const Date& date : unadjustedDates_)
        {
            adjustedDates_.push_back(calendar.adjust(date, convention));
        }
    }

    const std::vector<Date>& Schedule::adjustedDates() const
    {
        return adjustedDates_;
    }
    const std::vector<Date>& Schedule::unadjustedDates() const
    {
        return unadjustedDates_;
    }
    std::size_t Schedule::size() const
    {
        return adjustedDates_.size();
    }
    const std::size_t Schedule::numberOfCoupons() const
    {
        return adjustedDates_.size() > 1
            ? adjustedDates_.size() - 1
            : 0;
    }
}