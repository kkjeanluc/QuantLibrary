#pragma once
#include "MarketQuote.h"
#include "Core/DayCounter.h"
#include "Core/BusinessDayConvention.h"
#include <string>
namespace Quant
{
	class DepositQuote : public MarketQuote
	{
	public:
		DepositQuote(const Date& date, const Date& startDate, const Date& maturity, double bid, double ask,
			const std::string& indexName, const DayCounter& dayCounter,DayCounter::DayCountConvention convention, BusinessDayConvention businessDayConvention) :
			MarketQuote(date,
				startDate,
				maturity,				
				QuoteType::Deposit,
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
