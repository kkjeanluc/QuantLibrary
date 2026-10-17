#pragma once
#include "Payoff.h"
namespace Quant 
{
	class EuropeanPayoff : public Payoff
	{
	public: 
		explicit EuropeanPayoff(double strike, OptionType optionType);
		virtual double operator()(const std::vector<double>& spot) const override;
		
	};

}