#pragma once
#include "MarketQuote.h"
#include "Core/Period.h"
#include "Core/DayCounter.h"
#include "Core/BusinessDayConvention.h"
#include "InterestRateIndexes/IBORIndex.h"
#include <string>
#include <memory>
namespace Quant
{
	class IRSQuote : public MarketQuote
	{
	public:
		IRSQuote( const Date& quoteDate,  const Date& startDate, const Date& maturity, double bid, double ask,
			const Period& fixedAccrualFrequency, const Period& floatingAccrualFrequency, std::shared_ptr<const IBORIndex> index, const DayCounter& fixedLegDayCounter, const DayCounter& floatingLegDayCounter,
			DayCounter::DayCountConvention fixedConvention, DayCounter::DayCountConvention floatingConvention, BusinessDayConvention businessDayConvention, const Period& fixedPaymentFrequency, const Period& floatingPaymentFrequency) :
			MarketQuote(quoteDate, startDate, maturity,
				QuoteType::Swap,
				bid,
				ask,
				businessDayConvention
			),
			index_(std::move(index)),
			fixedLegDayCounter_(fixedLegDayCounter),
			floatingLegDayCounter_(floatingLegDayCounter),
			fixedConvention_(fixedConvention),
			floatingConvention_(floatingConvention),
			fixedAccrualFrequency_(fixedAccrualFrequency),
			floatingAccrualFrequency_(floatingAccrualFrequency),
			fixedPaymentFrequency_(fixedPaymentFrequency),
			floatingPaymentFrequency_(floatingPaymentFrequency)


		{

		}

		std::shared_ptr<const IBORIndex> index() const { return index_; };
		const Period& fixedAccrualFrequency() const { return fixedAccrualFrequency_; }
		const Period& floatingAccrualFrequency() const { return floatingAccrualFrequency_; }
		const Period& fixedPaymentFrequency() const { return fixedPaymentFrequency_; }
		const Period& floatingPaymentFrequency() const { return floatingPaymentFrequency_; }
		const DayCounter& fixedLegDayCounter() const { return fixedLegDayCounter_; }
		const DayCounter& floatingLegDayCounter() const { return floatingLegDayCounter_; }
		const DayCounter::DayCountConvention fixedConvention() const { return fixedConvention_; }
		const DayCounter::DayCountConvention floatingConvention() const { return floatingConvention_; }

	private:
		Period fixedAccrualFrequency_;
		Period floatingAccrualFrequency_;
		std::shared_ptr<const IBORIndex> index_;
		Period fixedPaymentFrequency_;
		Period floatingPaymentFrequency_;
		DayCounter::DayCountConvention fixedConvention_;
		DayCounter::DayCountConvention floatingConvention_;
		DayCounter fixedLegDayCounter_;
		DayCounter floatingLegDayCounter_;
	};
}
