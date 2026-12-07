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
		DepositQuote(const Date& quoteDate, const Date& startDate, const Date& maturity, double bid, double ask,
			const std::string& indexName, const DayCounter& dayCounter,DayCounter::DayCountConvention convention, BusinessDayConvention businessDayConvention, const Period& maturityTenor):
			MarketQuote(quoteDate,
				startDate,
				maturity,				
				QuoteType::Deposit,
				bid,
				ask,businessDayConvention),
			indexName_(indexName),
			dayCounter_(dayCounter),
			convention_(convention),
			maturityTenor_(maturityTenor)
			
		{
		};
		double yearFraction() const { return dayCounter_.yearFraction(quoteStartDate(), quoteMaturity(), convention_); }
		const DayCounter dayCounter() const { return dayCounter_; };
		const std::string& indexName() const { return indexName_; }
		const Period& maturityTenor()  const { return maturityTenor_; }

	private:
		std::string indexName_;
		DayCounter dayCounter_;
		DayCounter::DayCountConvention convention_;
		Period maturityTenor_;

	};
	
}
