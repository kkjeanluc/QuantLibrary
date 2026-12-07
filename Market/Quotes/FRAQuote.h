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
		FRAQuote(const Date& quoteDate, const Date& startDate, const Date& maturity, double bid, double ask, 
			const std::string& indexName, const DayCounter& dayCounter, DayCounter::DayCountConvention convention,BusinessDayConvention businessDayConvention, 
			const Period& startTenor,const Period& maturityTenor) :
			MarketQuote(quoteDate, startDate,
				maturity,				
				QuoteType::FRA,
				bid,
				ask,businessDayConvention),
			indexName_(indexName),
			dayCounter_(dayCounter),
			convention_(convention),
			startTenor_(startTenor),
			maturityTenor_(maturityTenor)
	
		{
		};

		const std::string& indexName() const { return indexName_; }
		double yearFraction() const { return dayCounter_.yearFraction(quoteStartDate(), quoteMaturity(), convention_); }
		const DayCounter dayCounter() const { return dayCounter_; }
		const Period& startTenor() const { return startTenor_; }
		const Period& maturityTenor()  const { return maturityTenor_; }
		
	private:
		std::string indexName_;
		DayCounter dayCounter_;
		DayCounter::DayCountConvention convention_;
		Period startTenor_;
		Period maturityTenor_;

		

	};
}
