#include "MarketData.h"
namespace Quant
{

	MarketData::MarketData(double spot, double vol, double rate, double exchangeRate)
		:spot_(spot),
		volatility_(vol),
		riskFreeRate_(rate),
		exchangeRate_(exchangeRate)
	{
	}
	double MarketData::spot() const
	{
		return spot_;
	}
	double MarketData::vol() const
	{
		return volatility_;
	}
	double MarketData::riskFreeRate() const
	{
		return riskFreeRate_;
	}
	double MarketData::exchangeRate() const
	{
		return exchangeRate_;
	}


}