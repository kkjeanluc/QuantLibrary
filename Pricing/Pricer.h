#pragma once
#include "Products/Option.h"
#include "Market/MarketData.h"
#include "Curves/ZCCurve.h"
namespace Quant 
{
	class Pricer
	{
	public:
		Pricer() = default;
		double price( const Option& option,const MarketData& marketdata, const ZCCurve& ZCCurve) const;

	};

	
}
