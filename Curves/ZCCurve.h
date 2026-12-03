#pragma once
#include "Curve.h"
#include <vector>


namespace Quant
{
	struct YieldPoint
	{
		Date maturity;
		double zCRate{};

	};

	class ZCCurve
	{
	public:
		explicit ZCCurve(const Curve& curve);
		double zCRate(Date maturity) const;
		//void add(const YieldPoint& Point) ;
		//void remove(double maturity);
		std::vector<YieldPoint> zCCurve() const;
		const Curve& discountFactorCurve()const;

	private:
		Curve curve_;
		std::vector<YieldPoint> zCCurve_;

	};
}
