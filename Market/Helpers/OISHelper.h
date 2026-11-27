#pragma once
#include "Market/Quotes/OISQuote.h"
#include "Instruments/OISSwap.h"
#include "Core/Schedule.h"
#include "Curves/Curve.h"

namespace Quant
{
    class OISHelper
    {
    public:
        OISHelper(
            const OISQuote& oIS, 
            const Curve& curve,
            const DayCounter& curveDayCounter,
            DayCounter::DayCountConvention curveConvention, 
            const Schedule& scheduleFixLeg,
            const Schedule& scheduleFloatLeg,
            double lowerBound=0.5,
            double upperBound=1.5,
            double tolerance=1e-12,
            unsigned int maxIterations=100);
       
        CurvePoint curvePoint() const;

    private:
        const OISQuote& oISQuote_;
        const Curve& curve_;
        const Schedule& scheduleFixLeg_;
        const Schedule& scheduleFloatLeg_;
        double lowerBound_;
        double upperBound_;
        double tolerance_;
        unsigned int maxIterations_;
        const DayCounter& curveDayCounter_;
        DayCounter::DayCountConvention curveConvention_;

    };
}
