#pragma once
#include <vector>
#include "Products/OptionType.h"
namespace Quant 
{
	class Payoff
	{
	public:
		explicit Payoff(double strike, OptionType optionType);
		virtual double operator() (const std::vector<double>& spot) const = 0;
		virtual ~Payoff() = default;
		double strike() const;
		OptionType optionType() const;

	private:
		double 	strike_;
		OptionType optionType_;

	};
}


