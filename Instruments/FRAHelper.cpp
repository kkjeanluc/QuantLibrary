
#include "FRAHelper.h"
#include "FRA.h"
#include "Curves/Interpolation.h"

#include <cmath>
#include <stdexcept>

namespace Quant
{
    FRAHelper::FRAHelper(const FRA& fRA, const Curve& curve)
        : fRA_(fRA), curve_(curve)
    {
    }

    CurvePoint FRAHelper::curvePoint(
        const DayCounter& curveDayCounter,
        DayCounter::DayCountConvention convention) const
    {
        const double time = curveDayCounter.yearFraction(
            curve_.referenceDate(),
            fRA_.maturityDate(),
            convention);

        const double value = discountFactor(
            curveDayCounter,
            convention);

        return CurvePoint{
            fRA_.maturityDate(),
            time,
            value
        };
    }

    double FRAHelper::discountFactor(
        const DayCounter& curveDayCounter,
        DayCounter::DayCountConvention convention) const
    {
        const double rate = fRA_.marketRate();
        const double alpha = fRA_.yearFraction();

        const double denominator = 1.0 + rate * alpha;

        if (!std::isfinite(denominator) || denominator <= 0.0)
        {
            throw std::invalid_argument(
                "FRAHelper: invalid discount factor denominator.");
        }

        const double startTime = curveDayCounter.yearFraction(
            curve_.referenceDate(),
            fRA_.startDate(),
            convention);

        // Interpolate or extrapolate the discount factor at the FRA start.
        const double discountFactorStart =
            Interpolation::logLinear(curve_, startTime);

        return discountFactorStart / denominator;
    }
}
