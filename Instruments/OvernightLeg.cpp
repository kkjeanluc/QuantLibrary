#include "OvernightLeg.h"
#include "Curves/Interpolation.h"
#include <memory>
#include <utility>
#include <stdexcept>
#include <cmath>
namespace Quant
{
    OvernightLeg::OvernightLeg(
        const Schedule& schedule,
        const DayCounter& dayCounter,
        DayCounter::DayCountConvention convention,
        std::shared_ptr<const OvernightIndex> index,
        double spread ):
        schedule_( schedule),
        dayCounter_(dayCounter),
        convention_(convention),
       index_(std::move(index)),
        spread_(spread) {}

    const Schedule& OvernightLeg::schedule() const { return schedule_; }
    const DayCounter& OvernightLeg::dayCounter() const { return dayCounter_; }
    const OvernightIndex& OvernightLeg::index() const { return *index_; }
    double OvernightLeg::spread() const { return spread_; }

    CashFlow OvernightLeg::coupon(
        double nominal,
        const Date& startDate,
        const Date& endDate,
        const Date& paymentDate,
        const std::vector<OvernightRatePeriod>& ratePeriods) const
    {
        //const std::vector<OvernightRatePeriod>& ratePeriods = OvernightLeg::generateRatePeriods(startDate, endDate);
        if (endDate < startDate || endDate == startDate)
        {
            throw std::invalid_argument(
                "OvernightLeg::coupon: endDate must be after startDate."
            );
        }

        if (ratePeriods.empty())
        {
            throw std::invalid_argument(
                "OvernightLeg::coupon: ratePeriods must not be empty."
            );
        }

        double compoundFactor = 1.0;
        double totalYearFraction = 0.0;

        for (const auto& period : ratePeriods)
        {
            if (period.yearFraction <= 0.0 ||
                !std::isfinite(period.yearFraction))
            {
                throw std::invalid_argument(
                    "OvernightLeg::coupon: invalid year fraction."
                );
            }

            if (!std::isfinite(period.rate))
            {
                throw std::invalid_argument(
                    "OvernightLeg::coupon: invalid overnight rate."
                );
            }

            const double factor =
                1.0 + period.rate * period.yearFraction;

            if (factor <= 0.0 || !std::isfinite(factor))
            {
                throw std::invalid_argument(
                    "OvernightLeg::coupon: invalid compounding factor."
                );
            }

            compoundFactor *= factor;
            totalYearFraction += period.yearFraction;
        }

        if (!std::isfinite(compoundFactor))
        {
            throw std::overflow_error(
                "OvernightLeg::coupon: compound factor overflow."
            );
        }

        const double couponRate =
            (compoundFactor - 1.0) / totalYearFraction;

        const double couponAmount =
            nominal * (
                compoundFactor - 1.0
                + spread_ * totalYearFraction
                );

        return CashFlow{
            startDate,
            endDate,
            paymentDate,
            couponRate,
            couponAmount
        };
    }


    std::vector<CashFlow> OvernightLeg::coupons(
        double nominal, const Curve& forwardCurve) const
       // const std::vector<std::vector<OvernightRatePeriod>>& couponRatePeriods) const
    {
         std::vector<std::vector<OvernightRatePeriod>> couponRatePeriods;

        const auto& dates = schedule_.adjustedDates(); 
        if (dates.size() < 2)
        {
            return {};
        }

        for (size_t i = 0; i +1< dates.size(); i++)
        {
            couponRatePeriods.push_back(projectRatePeriods(dates[i], dates[i + 1], forwardCurve));
        }     
      
        const std::size_t numberOfPeriods = dates.size() - 1;

        if (couponRatePeriods.size() != numberOfPeriods)
        {
            throw std::invalid_argument(
                "OvernightLeg::coupons: number of rate-period groups "
                "must match number of coupon periods"
            );
        }

        std::vector<CashFlow> cashFlows;
        cashFlows.reserve(numberOfPeriods);

        for (std::size_t i = 0; i < numberOfPeriods; ++i)
        {
            cashFlows.push_back(
                coupon(
                    nominal,
                    dates[i],
                    dates[i + 1],
                    dates[i + 1],
                    couponRatePeriods[i]));
                
            
        }

        return cashFlows;
    }
    std::vector<OvernightRatePeriod>OvernightLeg::generateRatePeriods(
            const Date& startDate,
            const Date& endDate) const
    {
        if (!(startDate < endDate))
        {
            throw std::invalid_argument(
                "OvernightLeg::generateRatePeriods: "
                "endDate must be after startDate."
            );
        }

        const auto calendar = index_->calendar();

        if (!calendar)
        {
            throw std::invalid_argument(
                "OvernightLeg::generateRatePeriods: "
                "index calendar must not be null."
            );
        }

        if (!calendar->isBusinessDay(startDate))
        {
            throw std::invalid_argument(
                "OvernightLeg::generateRatePeriods: "
                "startDate must be a business day."
            );
        }

        std::vector<OvernightRatePeriod> periods;

        Date currentDate = startDate;

        while (currentDate < endDate)
        {
            // Cherche le prochain jour ouvré.
            Date nextBusinessDay = currentDate + 1;

            while (!calendar->isBusinessDay(nextBusinessDay))
            {
                nextBusinessDay = nextBusinessDay + 1;
            }

            // Ne dépasse pas la fin de la période du coupon (enDate)
            Date periodEnd = endDate;

            if (nextBusinessDay < endDate)
            {
                periodEnd = nextBusinessDay;
            }

            const double alpha = dayCounter_.yearFraction(
                currentDate,
                periodEnd,
                convention_
            );

            periods.push_back(
                OvernightRatePeriod{
                    currentDate,
                    periodEnd,
                    0.0,  // rate de be given later
                    alpha
                }
            );

            currentDate = periodEnd;
        }

        return periods;
    }
    std::vector<OvernightRatePeriod> OvernightLeg::projectRatePeriods(
        const Date& startDate,
        const Date& endDate,
        const Curve& forwardCurve) const
    {
        auto periods = generateRatePeriods(startDate, endDate);

        const auto convention = convention_;

        for (auto& period : periods) {
            const double dfStart = Interpolation::logLinear(
                forwardCurve,
                period.accrualStartDate,
                convention
            );

            const double dfEnd = Interpolation::logLinear(
                forwardCurve,
                period.accrualEndDate,
                convention
            );

            if (dfStart <= 0.0 || dfEnd <= 0.0) {
                throw std::runtime_error(
                    "OvernightLeg: discount factors must be positive."
                );
            }

            period.rate =
                (dfStart / dfEnd - 1.0) / period.yearFraction;
        }

        return periods;
    }
    
}