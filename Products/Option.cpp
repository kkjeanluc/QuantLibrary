#include "Option.h"

namespace Quant {

	Option::Option(const Date& optionMatDate, 
		std::unique_ptr<Payoff> optionPayoff  ,
		const std::string& underlyingCcy,
		const std::string& productCcy)
		: optionMatDate_(optionMatDate),
		optionPayoff_(std::move(optionPayoff)),
		underlyingCcy_(underlyingCcy),
		productCcy_(productCcy)
	{
	}
	const std::string& Option::underlyingCcy() const
	{
		return underlyingCcy_;
	}
	const std::string& Option::productCcy() const
	{
		return productCcy_;
	}
	const Date& Option::optionMatDate() const
	{
		return optionMatDate_;
	}
	 const Payoff& Option::optionPayoff() const
	{
		return *optionPayoff_;
	}
}