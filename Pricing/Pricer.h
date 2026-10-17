#pragma once
#include "Products/Option.h"
#include "Market/MarketData.h"
#include "Market/YieldCurve.h"
namespace Quant 
{
	class Pricer
	{
	public:
		Pricer() = default;
		double price( const Option& option,const MarketData& marketdata, const YieldCurve& yieldCurve) const;

	};

	
}
