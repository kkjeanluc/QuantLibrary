#include "BlackScholesModel.h"
#include <cmath>

namespace Quant 
{
	double BlackScholesModel::price(const Option& option,
		const MarketData& marketData,
		const YieldCurve& yieldCure,
		const DayCounter& dayCounter) const
	{
		double K=option.optionPayoff().strike();
		double T= dayCounter.actual365(Date::today(),option.optionMatDate());
		double rate= marketData.riskFreeRate();
		double spot=marketData.spot();
		double volatility=marketData.vol();	
		OptionType optionType = option.optionPayoff().optionType();

		double d1 = (std::log(spot / K) + (rate + 0.5 * std::pow(volatility, 2)) * T) / (volatility * std::sqrt(T));
		double d2 = d1 - volatility * std::sqrt(T);

		if (optionType== OptionType::Call)
		{
			return spot * normalCDF(d1) - K * std::exp(-rate * T) * normalCDF(d2);
		}
		else
		{
			return K * std::exp(-rate * T) * normalCDF(-d2) - spot * normalCDF(-d1);
		}
		
		
		
	};
	double BlackScholesModel::normalCDF(double x)
	{
		return 0.5 * (1.0 + std::erf(x / std::sqrt(2.0)));
	};
}