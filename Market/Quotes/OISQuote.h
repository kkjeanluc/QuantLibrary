#pragma once
#include "MarketQuote.h"
#include "Core/Period.h"
#include "Core/DayCounter.h"
#include <string>
namespace Quant 
{
	class OISQuote: public MarketQuote
	{
	public:
		OISQuote(const Date& date, const Date& startDate, const Date& maturity, double bid, double ask,
			const Period& tenor, const std::string& indexName, const DayCounter& dayCounter, DayCounter::DayCountConvention convention, const Period& paymentFrequency):
		MarketQuote(date,
			startDate,
			maturity,
			QuoteType::OIS,
			bid,
			ask,
			dayCounter,
			convention),
			tenor_(tenor),
			indexName_(indexName),
			convention_(convention),
			paymentFrequency_(paymentFrequency)

		{
		};
		const Period& tenor() const { return tenor_; }
		const std::string& indexName() const { return indexName_; }
		const DayCounter::DayCountConvention& convention() const  { return convention_; }
		const Period& paymentFrequency() const { return paymentFrequency_; }
	private:
		Period tenor_;
		std::string indexName_;
		DayCounter::DayCountConvention convention_;
		Period paymentFrequency_;
	};
}
