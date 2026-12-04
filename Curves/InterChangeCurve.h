#pragma once
#include "Curve.h"
#include <vector>
namespace Quant 
{
	class InterChangeCurve
	{
	public:
		static Curve discountToRateCurve(const Curve& curve);
		static Curve rateToDiscountCurve(const Curve& curve);
	};
}
