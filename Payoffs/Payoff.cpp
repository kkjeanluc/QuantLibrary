#include "Payoff.h"
namespace Quant 
{
	Payoff::Payoff(double strike, OptionType optionType)
		:strike_(strike), optionType_(optionType)
	{
		
	}	
	double Payoff::strike() const
	{
		return strike_;
	}
	OptionType Payoff::optionType() const
	{
		return optionType_;
	}

}