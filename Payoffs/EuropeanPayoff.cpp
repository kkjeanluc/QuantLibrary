#include "EuropeanPayoff.h"
#include <algorithm>
#include <vector>
namespace Quant
{
	EuropeanPayoff::EuropeanPayoff(double strike, OptionType optionType):Payoff(strike, optionType)
	{
		
	}
	
	double EuropeanPayoff::operator() (const std::vector<double>& spot) const
	{
		if (optionType() == OptionType::Call)
		{
			return std::max(spot.back() - strike(), 0.0);
		}		

		return std::max(strike()- spot.back(), 0.0);

	}

}