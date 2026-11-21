#pragma once

#include "Core/Schedule.h"
#include "Core/DayCounter.h"
#include "CashFlow.h"
#include "Curves/Curve.h"
#include "InterestRateIndexes/OvernightIndex.h"

#include <memory>
#include <vector>

namespace Quant
{
    struct OvernightRatePeriod
    {
        Date accrualStartDate;
        Date accrualEndDate;
        double rate;
        double yearFraction;
    };

    class OvernightLeg
    {
    public:
        OvernightLeg(
            const Schedule& schedule,
            const DayCounter& dayCounter,
            DayCounter::DayCountConvention convention,
            std::shared_ptr<const OvernightIndex> index,
            double spread = 0.0);

        const Schedule& schedule() const;
        const DayCounter& dayCounter() const;
        const OvernightIndex& index() const;
        double spread() const;
        std::vector<OvernightRatePeriod>generateRatePeriods(
            const Date& startDate,
            const Date& endDate) const;
        std::vector<OvernightRatePeriod> projectRatePeriods(
            const Date& startDate,
            const Date& endDate,
            const Curve& forwardCurve) const;
        CashFlow coupon(
            double nominal,
            const Date& startDate,
            const Date& endDate,
            const Date& paymentDate,
          const std::vector<OvernightRatePeriod>& ratePeriods) const;

        std::vector<CashFlow> coupons(
            double nominal, const Curve& forwardCurve) const;
           // const std::vector<std::vector<OvernightRatePeriod>>& couponRatePeriods) const;

    private:
        Schedule schedule_;
        DayCounter dayCounter_;
        DayCounter::DayCountConvention convention_;
        std::shared_ptr<const OvernightIndex> index_;
        double spread_;
    };
}
