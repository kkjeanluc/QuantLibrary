#include "DepositRateHelper.h"
#include "Curves/Interpolation.h"
#include <cmath>
#include <stdexcept>

namespace Quant
{
    DepositRateHelper::DepositRateHelper(const DepositQuote& deposit, const Curve& curve)
        : deposit_(deposit),
        curve_(curve)
    {
    }
    CurvePoint DepositRateHelper::curvePoint() const
    {
        const double time = curve_.dayCounter().yearFraction(curve_.referenceDate(), deposit_.quoteMaturity(), curve_.convention());
        return CurvePoint{ deposit_.quoteMaturity(), time, discountFactor()};
        
    }

    double DepositRateHelper::discountFactor() const
    {
   
        const double rate = deposit_.mid(); // According to convention used
        const double alpha = deposit_.yearFraction();//.dayCounter().yearFraction(deposit_.quoteStartDate(), deposit_.quoteMaturity(), deposit_.convention());

         double discountFactorStart;
        try
        {
            discountFactorStart = curve_.findPoint(deposit_.quoteStartDate()).value;


        }
        catch (const std::out_of_range&)
        {
            discountFactorStart = Interpolation::logLinear(curve_, deposit_.quoteStartDate());

        }
        const double denominator = 1.0 + rate * alpha;

        if (!std::isfinite(denominator) || denominator <= 0.0)
        {
            throw std::invalid_argument(
                "DepositRateHelper: invalid discount factor denominator.");
        }

        return discountFactorStart / denominator;
    }
}