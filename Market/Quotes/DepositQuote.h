#pragma once
#include "MarketQuote.h"
#include "Core/DayCounter.h"
#include <string>
namespace Quant
{
	class DepositQuote : public MarketQuote
	{
	public:
		DepositQuote(const Date& date, const Date& startDate, const Date& maturity, double bid, double ask,
			const std::string& indexName, const DayCounter& dayCounter,DayCounter::DayCountConvention convention) :
			MarketQuote(date,
				startDate,
				maturity,				
				QuoteType::Deposit,
				bid,
				ask,
				dayCounter,
				convention),
			indexName_(indexName)
			
		{
		};

		const std::string& indexName() const { return indexName_; }

	private:
		std::string indexName_;
	

	};
	
}
