#include "DepositRateHelper.h"

#include <cmath>
#include <stdexcept>

namespace Quant
{
    DepositRateHelper::DepositRateHelper(const Deposit& deposit, const Curve& curve)
        : deposit_(deposit),curve_(curve)
    {
    }
    CurvePoint DepositRateHelper::curvePoint(const DayCounter& curveDayCounter, DayCounter::DayCountConvention convention) const
    {
        const double time = curveDayCounter.yearFraction(curve_.referenceDate(), deposit_.maturityDate(), convention);
        return CurvePoint{ deposit_.maturityDate(), time, discountFactor()};
        
    }

    double DepositRateHelper::discountFactor() const
    {
        const double rate = deposit_.marketRate();
        const double alpha = deposit_.yearFraction();

        const double denominator = 1.0 + rate * alpha;

        if (!std::isfinite(denominator) || denominator <= 0.0)
        {
            throw std::invalid_argument(
                "DepositRateHelper: invalid discount factor denominator.");
        }

        return 1.0 / denominator;
    }
}