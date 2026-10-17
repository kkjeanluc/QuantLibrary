#pragma once
namespace Quant 
{
	class MarketData 
	{ 

	public:
		MarketData(double spot, double volatility, double riskFreeRate, double exchangeRate);

		double spot() const;
		double vol() const;
		double riskFreeRate() const;
		double exchangeRate() const;
	private:
		double spot_;
		double volatility_;
		double riskFreeRate_;
		double exchangeRate_;

	};
}
