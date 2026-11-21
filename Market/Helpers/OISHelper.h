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
            double lowerBound,
            double upperBound,
            double tolerance,
            unsigned int maxIterations);
       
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
