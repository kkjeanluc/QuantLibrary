#pragma once
#include "Core/Period.h"
#include "CurveGrid.h"
#include "Curve.h"
#include "Core/DayCounter.h"
namespace Quant
{
	class Interpolation 
	{ 
	public: 
		
		static Curve linear(const Curve& curve, const CurveGrid& curveGrid, DayCounter::DayCountConvention convention);
		static Curve logLinear(const Curve& curve, const CurveGrid& curveGrid, DayCounter::DayCountConvention convention);
		static double logLinear(const Curve& curve, double time);
		static double logLinear(const Curve& curve, const Date& date, DayCounter::DayCountConvention convention);
		static double periodConversion(
			const Period& period,
			const Date& referenceDate,
			DayCounter::DayCountConvention convention);
	private:
		static double extrapolateLinear(
			const Curve& curve,
			double time);

		static double extrapolateLogLinear(
			const Curve& curve,
			double time);
		Interpolation() = delete;
	};
}
