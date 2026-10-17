#pragma once
#include "Core/Date.h"
#include "Payoffs/Payoff.h"
#include <string>
#include <memory>


namespace Quant 
{

	class Option
	{	
	public:
		Option(const Date& optionMatDate,
			std::unique_ptr<Payoff> optionPayoff,
			const std::string& underlyingCcy,
			const std::string& productCcy);
		const std::string& underlyingCcy() const;
		const std::string& productCcy() const;
		const Date& optionMatDate() const;
		const Payoff& optionPayoff() const;
	private:
		std::string underlyingCcy_;
		std::string productCcy_;
		Date optionMatDate_;
		std::unique_ptr<Payoff> optionPayoff_;


	};

}
