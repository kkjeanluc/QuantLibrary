#include "DepositRateHelper.h"
#include <cmath>
#include <stdexcept>

namespace Quant
{
    DepositRateHelper::DepositRateHelper(const DepositQuote& deposit, const Curve& curve)
        : deposit_(deposit),
        curve_(curve)
    {
    }
    CurvePoint DepositRateHelper::curvePoint(const DayCounter& curveDayCounter, DayCounter::DayCountConvention convention) const
    {
        const double time = curveDayCounter.yearFraction(curve_.referenceDate(), deposit_.quoteMaturity(), convention);
        return CurvePoint{ deposit_.quoteMaturity(), time, discountFactor()};
        
    }

    double DepositRateHelper::discountFactor() const
    {
        if (!(deposit_.quoteStartDate()== curve_.referenceDate())) // For the first instruments (deposit) make sure refdate=quoteStartDate
        {
            throw std::invalid_argument ("DepositRateHelper: deposit start date must match curve reference date."); 
        }
        const double rate = deposit_.mid(); // According to convention used
        const double alpha = deposit_.yearFraction();//.dayCounter().yearFraction(deposit_.quoteStartDate(), deposit_.quoteMaturity(), deposit_.convention());

        const double denominator = 1.0 + rate * alpha;

        if (!std::isfinite(denominator) || denominator <= 0.0)
        {
            throw std::invalid_argument(
                "DepositRateHelper: invalid discount factor denominator.");
        }

        return 1.0 / denominator;
    }
}