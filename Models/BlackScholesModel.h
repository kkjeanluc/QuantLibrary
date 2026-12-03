#pragma once
#include "PricingModel.h"
#include "Core/DayCounter.h"

namespace Quant 
{
	class BlackScholesModel : public PricingModel
	{
	public:

		double price(const Option& option,
			const MarketData& marketData, 
			const ZCCurve& yieldCure,
			const DayCounter& dayCounter) const override;
		 static double  normalCDF(double x);
		
	};
}
