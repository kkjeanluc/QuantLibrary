#pragma once
#include "MarketQuote.h"
#include "Core/Period.h"
#include "Core/DayCounter.h"
#include <string>
namespace Quant
{
	class FRAQuote : public MarketQuote
	{
	public:
		FRAQuote(const Date& date, const Date& maturity, const Date& startDate, double nominal, double bid, double ask,
			const std::string& indexName, DayCounter::DayCountConvention dayCounter) :
			MarketQuote(date, maturity,
				startDate,
				QuoteType::FRA,
				nominal,
				bid,
				ask),
			indexName_(indexName),
			dayCounter_(dayCounter)
		{
		};

		const std::string& indexName() const { return indexName_; }
		const DayCounter::DayCountConvention& dayCounter() const  { return dayCounter_; }
	private:
		std::string indexName_;
		DayCounter::DayCountConvention dayCounter_;

	};
}
