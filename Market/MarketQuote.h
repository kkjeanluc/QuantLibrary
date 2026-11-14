#pragma once
#include "Core/Date.h"
namespace Quant
{	
	enum class QuoteType {
		OIS,
		FRA,
		Swap,
		Option,
		Swaption
	};
	class MarketQuote
	{
	public:
		MarketQuote(const Date& date, const Date& maturity, const Date& startDate,QuoteType type,double nominal,double bid,double ask):
			quoteDate_(date),
			quoteMaturity_(maturity),
			quoteStartDate_(startDate),
			quoteType_(type),
			bid_(bid),
			ask_(ask){};
		virtual ~MarketQuote() = default;

		const Date& quoteDate() const { return quoteDate_; }
		const Date& quoteMaturity() const  { return quoteMaturity_; }
		const Date& quoteStartDate() const { return quoteStartDate_; }
		QuoteType quoteType() const { return quoteType_; }
		double bid() const { return bid_; }
		double ask() const { return ask_; }
	private:
		Date quoteDate_;
		Date quoteMaturity_;
		Date quoteStartDate_;
		QuoteType quoteType_;
		double bid_;
		double ask_;
	};

}
