
#include "Market/Helpers/IRSHelper.h"
#include"Curves/Curve.h"
#include <stdexcept>
#include <cmath>
namespace Quant 
{
    IRSHelper::IRSHelper(
        const IRSQuote& iRS,
        const Curve& curve,
        const DayCounter& curveDayCounter,
        DayCounter::DayCountConvention curveConvention,
        const Schedule& scheduleFixLeg,
        const Schedule& scheduleFloatLeg,
        double lowerBound,
        double upperBound,
        double tolerance,
        unsigned int maxIterations) :
        iRS_(iRS),
        curve_(curve),
        curveDayCounter_(curveDayCounter),
        curveConvention_(curveConvention),
        scheduleFixLeg_(scheduleFixLeg),
        scheduleFloatLeg_(scheduleFloatLeg),
        lowerBound_(lowerBound),
        upperBound_(upperBound),
        tolerance_(tolerance),
        maxIterations_(maxIterations)
    {

        if (lowerBound_ >= upperBound_)
        {
            throw std::invalid_argument(
                "OISHelper: lowerBound must be lower than upperBound."
            );
        }

        if (tolerance_ <= 0.0 || !std::isfinite(tolerance_))
        {
            throw std::invalid_argument(
                "OISHelper: tolerance must be positive and finite."
            );
        }

        if (maxIterations_ == 0)
        {
            throw std::invalid_argument(
                "OISHelper: maxIterations must be positive."
            );
        }

        if (!(curve_.referenceDate() < iRS_.quoteMaturity()))
        {
            throw std::invalid_argument(
                "OISHelper: maturity must be after curve reference date."
            );
        }
    }
    /*
    CurvePoint IRSHelper::curvePoint() const
    {
        /// implementation
        return;
    }*/
        
        
}