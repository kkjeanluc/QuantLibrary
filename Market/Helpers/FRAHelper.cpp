
#include "FRAHelper.h"
#include "Curves/Interpolation.h"
#include <cmath>
#include <stdexcept>

namespace Quant
{
    FRAHelper::FRAHelper(const FRAQuote& fRA, const Curve& curve)
        : fRA_(fRA), curve_(curve)
    {
    }

    CurvePoint FRAHelper::curvePoint(
        const DayCounter& curveDayCounter,
        DayCounter::DayCountConvention convention) const
    {

        double discountFactorStart;
        try
        {
             discountFactorStart = curve_.findPoint(fRA_.quoteStartDate()).value;
              

          }
        catch (const std::out_of_range&)
        {
            discountFactorStart =Interpolation::logLinear(curve_, fRA_.quoteStartDate(), convention);
  
        }

       const double  time = curveDayCounter.yearFraction(
            curve_.referenceDate(),
            fRA_.quoteMaturity(),
            convention);

        const double rate = fRA_.mid();  // According to convention used
        const double alpha = fRA_.yearFraction();//.dayCounter().yearFraction(fRA_.quoteStartDate(), fRA_.quoteMaturity(), fRA_.convention());

        const double denominator = 1.0 + rate * alpha;

        if (!std::isfinite(denominator) || denominator <= 0.0)
        {
            throw std::invalid_argument(
                "FRAHelper: invalid discount factor denominator.");
        }

        const double  value = discountFactorStart / denominator;
        return CurvePoint{
        fRA_.quoteMaturity(),
        time,
        value
        };



    }

}
