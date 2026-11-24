#pragma once
#include "MarketQuote.h"
#include "Core/Period.h"
#include "Core/BusinessDayConvention.h"
#include "Core/DayCounter.h"
#include <string>
namespace Quant
{
	class FRAQuote : public MarketQuote
	{
	public:
		FRAQuote(const Date& date, const Date& startDate, const Date& maturity, double bid, double ask,
			const std::string& indexName, const DayCounter& dayCounter, DayCounter::DayCountConvention convention,BusinessDayConvention businessDayConvention) :
			MarketQuote(date, startDate, 
				maturity,				
				QuoteType::FRA,
				bid,
				ask,
				dayCounter,
				convention, businessDayConvention),
			indexName_(indexName)
	
		{
		};

		const std::string& indexName() const { return indexName_; }

		
	private:
		std::string indexName_;
		

	};
}
