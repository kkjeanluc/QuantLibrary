#pragma once
#include "Market/Quotes/IRSQuote.h"
#include "Curves/Curve.h"
#include "Core/Schedule.h"
namespace Quant 
{
	class IRSHelper 
	{
	public:
        IRSHelper(
        const IRSQuote& iRS,
            const Curve& forwardCurve,
            const Curve& discountCurve,
            const DayCounter& curveDayCounter,
            DayCounter::DayCountConvention curveConvention,
            const Schedule& scheduleFixLeg,
            const Schedule& scheduleFloatLeg,
            double lowerBound = 0.5,
            double upperBound = 1.5,
            double tolerance = 1e-10,
            unsigned int maxIterations = 100);

            CurvePoint curvePoint() const;
	private:
        const IRSQuote& iRSQuote_;
        const Curve& forwardCurve_;
        const Curve& discountCurve_;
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
