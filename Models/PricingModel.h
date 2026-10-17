#pragma once
#include "Market/MarketData.h"
#include "Market/YieldCurve.h"
#include "Payoffs/Payoff.h"
#include "Products/Option.h"
#include "Core/DayCounter.h"
namespace Quant 
{
	class PricingModel 
	{
	public:
		
		virtual double price(const Option& option,
			const MarketData& marketData,
			const YieldCurve& yieldCure,
			const DayCounter& dayCounter) const =0;


		virtual ~PricingModel() = default;

	};
}
