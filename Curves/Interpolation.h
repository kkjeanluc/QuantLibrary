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
		
		static Curve linear(const Curve& curve, const CurveGrid& curveGrid);
		static Curve logLinear(const Curve& curve, const CurveGrid& curveGrid);
		static double logLinear(const Curve& curve, double time);
		static double logLinear(const Curve& curve, const Date& date);
		static double linear(const Curve& curve, double time);
		static double linear(const Curve& curve, const Date& date);
		static double periodConversion(const Period& period,const Date& referenceDate,const DayCounter& dayCounter,DayCounter::DayCountConvention convention);
	private:
		static double extrapolateFlat(
			const Curve& curve,
			double time);

		static double extrapolateLogLinear(
			const Curve& curve,
			double time);

		Interpolation() = delete;
	};
}
