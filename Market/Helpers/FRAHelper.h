#pragma once
#include "Market/Quotes/FRAQuote.h"
#include "Curves/Curve.h"

namespace Quant
{
    class FRAHelper
    {
    public:
        FRAHelper(const FRAQuote& fRA, const Curve& curve);

        //double discountFactor(const DayCounter& curveDayCounter,DayCounter::DayCountConvention convention) const;
        CurvePoint curvePoint(const DayCounter& curveDayCounter, DayCounter::DayCountConvention convention) const;

    private:
        FRAQuote fRA_;
        const Curve& curve_;
    };
}
