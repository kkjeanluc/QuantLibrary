#pragma once
#include "MarketQuote.h"
#include "Core/Period.h"
#include "Core/DayCounter.h"
#include <string>
namespace Quant
{
	class SwapQuote : public MarketQuote
	{
	public:
		SwapQuote(Date& date, Date& startDate, Date& maturity , double nominal, double bid, double ask,
			Period tenor, std::string indexName, const DayCounter& dayCounter,
			DayCounter::DayCountConvention convention, Period paymentFrequency) :
			MarketQuote(date,startDate, maturity				,
				QuoteType::Swap,
				bid,
				ask, 
				dayCounter,
				convention
				),
			tenor_(tenor),
			indexName_(indexName),
			paymentFrequency_(paymentFrequency)

		{
		};
		const Period& tenor() const { return tenor_; }
		const std::string& indexName() const { return indexName_; }
		//const DayCounter::DayCountConvention& dayCounter() const { return dayCounter_; }
		const Period& paymentFrequency() const { return paymentFrequency_; }
	private:
		Period tenor_;
		std::string indexName_;
		Period paymentFrequency_;
	};
}
