#pragma once
#include "MarketQuote.h"
#include "Core/Period.h"
#include "Core/DayCounter.h"
#include "Core/BusinessDayConvention.h"
#include <string>
namespace Quant
{
	class SwapQuote : public MarketQuote
	{
	public:
		SwapQuote(Date& date, Date& startDate, Date& maturity , double nominal, double bid, double ask,
			const Period& fixedAccrualFrequency, const Period& floatingAccrualFrequency, std::string indexName, const DayCounter& dayCounter,
			DayCounter::DayCountConvention convention, BusinessDayConvention businessDayConvention,const Period& fixedPaymentFrequency, const Period& floatingPaymentFrequency) :
			MarketQuote(date,startDate, maturity,
				QuoteType::Swap,
				bid,
				ask, 
				dayCounter,
				convention,businessDayConvention
				),
			indexName_(indexName),
			fixedAccrualFrequency_(fixedAccrualFrequency),
			floatingAccrualFrequency_(floatingAccrualFrequency),
			fixedPaymentFrequency_(fixedPaymentFrequency),
			floatingPaymentFrequency_(floatingPaymentFrequency)
		{

		};

		const std::string& indexName() const { return indexName_; }
		const Period& fixedAccrualFrequency() const { return fixedAccrualFrequency_; }
		const Period& floatingAccrualFrequency() const { return floatingAccrualFrequency_; }
		const Period& fixedPaymentFrequency() const { return fixedPaymentFrequency_; }
		const Period& floatingPaymentFrequency() const { return floatingPaymentFrequency_; }
	private:
		Period fixedAccrualFrequency_;
		Period floatingAccrualFrequency_;
		std::string indexName_;
		Period fixedPaymentFrequency_;
		Period floatingPaymentFrequency_;
	};
}
