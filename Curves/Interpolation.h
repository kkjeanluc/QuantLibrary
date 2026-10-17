#pragma once
#include "Core/Period.h"
#include "CurveGrid.h"
#include "Curve.h"
namespace Quant
{
	class Interpolation 
	{ 
	public: 
		
		static Curve linear(const Curve& curve, const CurveGrid& curveGrid);
		static Curve logLinear(const Curve& curve, const CurveGrid& curveGrid);
		static double periodConversion(const Period& period);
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
