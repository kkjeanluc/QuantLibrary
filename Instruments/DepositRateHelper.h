#pragma once

#include "Deposit.h"
#include "Curves/Curve.h"

namespace Quant
{
    class DepositRateHelper
    {
    public:
        explicit DepositRateHelper(const Deposit& deposit,const Curve& curve);

        double discountFactor() const;
        CurvePoint curvePoint(const DayCounter& curveDayCounter,DayCounter::DayCountConvention convention) const;

    private:
        Deposit deposit_;
        const Curve& curve_;
    };
}
