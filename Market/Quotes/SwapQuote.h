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
		SwapQuote(Date& date, Date& maturity, Date& startDate, double nominal, double bid, double ask,
			Period tenor, std::string indexName, DayCounter::DayCountConvention dayCounter, Period paymentFrequency) :
			MarketQuote(date, maturity,
				startDate,
				QuoteType::Swap,
				nominal,
				bid,
				ask),
			tenor_(tenor),
			indexName_(indexName),
			dayCounter_(dayCounter),
			paymentFrequency_(paymentFrequency)

		{
		};
		const Period& tenor() const { return tenor_; }
		const std::string& indexName() const { return indexName_; }
		const DayCounter::DayCountConvention& dayCounter() const { return dayCounter_; }
		const Period& paymentFrequency() const { return paymentFrequency_; }
	private:
		Period tenor_;
		std::string indexName_;
		DayCounter::DayCountConvention dayCounter_;
		Period paymentFrequency_;
	};
}
