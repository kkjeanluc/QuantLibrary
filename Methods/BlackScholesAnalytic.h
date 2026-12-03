#pragma once
#include "AnalyticMethod.h"
namespace Quant 
{
	class BlackScholesAnalytic : public AnalyticMethod
	{
	public: 
		double price(const Option& option,
			const MarketData& marketData,
			const ZCCurve& yieldCure,
			const DayCounter& dayCounter) const override;
		static double  normalCDF(double x);
	};
}