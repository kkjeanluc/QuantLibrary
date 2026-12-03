#include "Pricer.h"
namespace Quant 
{
	double Pricer::price(const Option& option, const MarketData& marketdata, const ZCCurve& ZCCurve) const
	{
		std::vector<double> spot = { marketdata.spot() };
		return option.optionPayoff()(spot);
	}

}