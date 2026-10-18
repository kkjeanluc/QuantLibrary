#pragma once

#include "FRA.h"
#include "Curves/Curve.h"

namespace Quant
{
    class FRAHelper
    {
    public:
        explicit FRAHelper(const FRA& deposit, const Curve& curve);

        double discountFactor(const DayCounter& curveDayCounter,DayCounter::DayCountConvention convention) const;
        CurvePoint curvePoint(const DayCounter& curveDayCounter, DayCounter::DayCountConvention convention) const;

    private:
        FRA fRA_;
        const Curve& curve_;
    };
}
