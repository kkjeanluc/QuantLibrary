#pragma once
#include "Market/Quotes/DepositQuote.h"
#include "Curves/Curve.h"

namespace Quant
{
    class DepositRateHelper
    {
    public:
        explicit DepositRateHelper(const DepositQuote& deposit,const Curve& curve);

        double discountFactor() const;
        CurvePoint curvePoint(const DayCounter& curveDayCounter,DayCounter::DayCountConvention convention) const;

    private:
        DepositQuote deposit_;
        const Curve& curve_;
    };
}
