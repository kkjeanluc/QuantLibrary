#pragma once
#include "Core/Date.h"
#include "Core/DayCounter.h"
#include "Core/BusinessDayConvention.h"
namespace Quant
{	
	enum class QuoteType {
		OIS,
		Deposit,
		FRA,
		Swap,
		Option,
		Swaption
	};
	class MarketQuote
	{
	public:
		MarketQuote(const Date& date,
			const Date& startDate,
			const Date& maturity,
			QuoteType type,
			double bid,
			double ask, 
			BusinessDayConvention businessDayConvention= BusinessDayConvention::ModifiedFollowing):
			quoteDate_(date),
			quoteStartDate_(startDate),
			quoteMaturity_(maturity),
			quoteType_(type),
			bid_(bid),
			ask_(ask),	
			businessDayConvention_(businessDayConvention){};
		virtual ~MarketQuote() = default;
		const Date& quoteDate() const { return quoteDate_; }
		const Date& quoteMaturity() const  { return quoteMaturity_; }
		const Date& quoteStartDate() const { return quoteStartDate_; }
		QuoteType quoteType() const { return quoteType_; }
		double bid() const { return bid_; }
		double ask() const { return ask_; }
		double mid() const { return (bid_+ask_)/2.0; }
		BusinessDayConvention businessDayConvention() const { return businessDayConvention_; }

		void setDates(const Date& startDate, const Date& maturityDate)
		{
			quoteStartDate_ = startDate;
			quoteMaturity_ = maturityDate;
		}

	private:
		Date quoteDate_;
		Date quoteMaturity_;
		Date quoteStartDate_;
		QuoteType quoteType_;
		double bid_;
		double ask_;
		BusinessDayConvention businessDayConvention_;
		
	};

}
