#include "InterChangeCurve.h"
#include <algorithm>
#include "Curves/Interpolation.h"
#include <cmath>
#include <stdexcept>

namespace Quant
{
	Curve InterChangeCurve::discountToRateCurve(const Curve& curve)
	{

		if (curve.curve().empty())
		{
			throw std::runtime_error("DF curve is empty");
		}
		if (curve.type() != CurveType::DiscountFactor)
		{
			throw std::invalid_argument(
				"discountToRateCurve requires a discount factor curve"
			);
		}

		std::vector<CurvePoint> yieldPoints;

		for (const auto& yieldPoint : curve.curve())

		{
			if (yieldPoint.time == 0.0)
			{
				continue;
			}

			if (yieldPoint.time < 0.0 || yieldPoint.value <= 0.0)
			{
				throw std::invalid_argument(" The yieldPoint is not valid");
			}

			auto rate = -std::log(yieldPoint.value) / yieldPoint.time;
			auto maturity = yieldPoint.maturity;
			auto time = yieldPoint.time;
			yieldPoints.push_back(CurvePoint{ maturity,time,rate });

		}

		if (yieldPoints.empty())
		{
			throw std::runtime_error("Zero curve is empty");
		}
		Curve rateCurve(yieldPoints, curve.referenceDate(), curve.dayCounter(), curve.convention(),CurveType::ZeroRate);
		return rateCurve;

	}

	 Curve InterChangeCurve::rateToDiscountCurve(const Curve& curve)
	{

		 if (curve.curve().empty())
		 {
			 throw std::runtime_error("DF curve is empty");
		 }

		 if (curve.type() != CurveType::ZeroRate)
		 {
			 throw std::invalid_argument(
				 "rateToDiscountCurve requires a ZeroRate  curve"
			 );
		 }

		 std::vector<CurvePoint> yieldPoints;

		 for (const auto& yieldPoint : curve.curve())

		 {
			 if (yieldPoint.time <= 0.0|| !std::isfinite(yieldPoint.value))
			 {
				 throw std::invalid_argument(" The yieldPoint is not valid");
			 }

			 auto df = std::exp(-yieldPoint.value* yieldPoint.time);
			 auto maturity = yieldPoint.maturity;
			 auto time = yieldPoint.time;
			 yieldPoints.push_back(CurvePoint{ maturity,time,df });

		 }

		 if (yieldPoints.empty())
		 {
			 throw std::runtime_error("Zero curve is empty");
		 }
		 Curve dfCurve(yieldPoints, curve.referenceDate(), curve.dayCounter(), curve.convention(), CurveType::DiscountFactor);
		 return dfCurve;


	}
}