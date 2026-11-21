#include "OISHelper.h"
#include"Core/Schedule.h"
#include "Math/RootFinder.h"
#include <stdexcept>
#include <cmath>
namespace Quant 
{
	OISHelper::OISHelper(
		const OISQuote& oIS,
		const Curve& curve, 
		const DayCounter& curveDayCounter,
		DayCounter::DayCountConvention curveConvention, 
		const Schedule& scheduleFixLeg,
		const Schedule& scheduleFloatLeg,
		double lowerBound,
		double upperBound,
		double tolerance,
		unsigned int maxIterations):
		oISQuote_(oIS),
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
		
			if (!(curve_.referenceDate() < oISQuote_.quoteMaturity()))
			{
				throw std::invalid_argument(
					"OISHelper: maturity must be after curve reference date."
				);
			}
		
	}
	CurvePoint OISHelper::curvePoint() const
	{
		FixedLeg fixedLeg(
			scheduleFixLeg_,
			oISQuote_.mid(), 
			oISQuote_.dayCounter(),
			oISQuote_.convention());
		OvernightLeg overnightLeg(
			scheduleFloatLeg_,
			oISQuote_.index()->dayCounter(),
			oISQuote_.index()->convention(),
			oISQuote_.index()
		);
		OISSwap swap(fixedLeg, overnightLeg, 1.0, curve_);
		const Date& maturity= oISQuote_.quoteMaturity();
		double time = curveDayCounter_.yearFraction(curve_.referenceDate(), maturity, curveConvention_);
		
		//function to be evaluate
		auto objective = [&](double candidateDF)
			{

				Curve trialCurve = curve_;

				trialCurve.addPoint(
					CurvePoint{ maturity, time, candidateDF }
				);

				return swap.npv(trialCurve);
			};

		double  discountFactor = RootFinder::bisection(objective, lowerBound_, upperBound_, tolerance_, maxIterations_);

		return CurvePoint{ maturity,time, discountFactor };




	}

}