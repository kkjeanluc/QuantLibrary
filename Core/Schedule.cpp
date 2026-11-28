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

        if (!(startDate < endDate))
            throw std::invalid_argument(
                "Schedule: endDate must be strictly greater than startDate");

        if (rule == DateGenerationRule::Forward)
        {
            unadjustedDates_.push_back(startDate);
            Date refDate = startDate;
            Period cumulativePeriod = tenor;

            while (true)
            {
                Date nextDate = refDate.addPeriod(cumulativePeriod);

                if (endOfMonth && startDate.isEndOfMonth())
                {
                    nextDate = nextDate.endOfMonth();
                }

                if (!(nextDate < endDate))
                    break;

                unadjustedDates_.push_back(nextDate);
                cumulativePeriod = Period{ cumulativePeriod.length() + tenor.length(),cumulativePeriod.periodicity() };
               // currentDate = nextDate;
            }

            if (!(unadjustedDates_.back() == endDate))
            {
                unadjustedDates_.push_back(endDate);
            }
        }
        else if (rule == DateGenerationRule::Backward)
        {
            unadjustedDates_.push_back(endDate);
            Date refDate = endDate;
            Period cumulativePeriod = tenor;
            while (true)
            {
                Date previousDate = refDate.withdrawPeriod(cumulativePeriod);

                if (endOfMonth && endDate.isEndOfMonth())
                {
                    previousDate = previousDate.endOfMonth();
                }

                if (!(startDate < previousDate))
                    break;

                unadjustedDates_.push_back(previousDate);
                 cumulativePeriod= Period{ cumulativePeriod.length() + tenor.length(),cumulativePeriod.periodicity() };
               // currentDate = previousDate;
            }

            if (!(unadjustedDates_.back() == startDate))
            {
                unadjustedDates_.push_back(startDate);
            }

            std::reverse(
                unadjustedDates_.begin(),
                unadjustedDates_.end());
        }
        else
        {
            throw std::invalid_argument("Unsupported date generation rule");
        }   

        for (const Date& date : unadjustedDates_)
        {

            Date adjustedDate = calendar.adjust(date, convention);
            if (!adjustedDates_.empty() &&
                adjustedDate < adjustedDates_.back())
            {
                throw std::invalid_argument(
                    "Schedule: adjusted dates are not chronologically ordered."
                );
            }

            if (!findDate(adjustedDate))
            {
                adjustedDates_.push_back(adjustedDate);
               // // Avoid duplicate adjusted dates caused by calendar adjustment
            }
           
        }
    }
    bool Schedule::findDate(const Date& date) const
    {
        auto it = std::find_if(
            adjustedDates_.begin(),
            adjustedDates_.end(),
            [&date](const Date& d)
            {
                return d == date;
            });

        return it != adjustedDates_.end();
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