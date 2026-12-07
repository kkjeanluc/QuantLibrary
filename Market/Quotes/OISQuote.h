#pragma once
#include "MarketQuote.h"
#include "Core/Period.h"
#include "Core/DayCounter.h"
#include "InterestRateIndexes/OvernightIndex.h"
#include "Core/BusinessDayConvention.h"
#include <string>
#include <memory>
#include <stdexcept>

namespace Quant 
{
	class OISQuote: public MarketQuote
	{
	public:
		OISQuote(const Date& quoteDate, const Date& startDate, const Date& maturity, double bid, double ask,
			const Period& fixedAccrualFrequency, std::shared_ptr<const OvernightIndex> index, const DayCounter& fixedLegDayCounter, const DayCounter& floatingLegDayCounter,
			DayCounter::DayCountConvention fixedConvention, DayCounter::DayCountConvention floatingConvention, BusinessDayConvention businessDayConvention, const Period& fixedPaymentFrequency, const Period& floatingPaymentFrequency, const Period& maturityTenor):
			MarketQuote(quoteDate,
			startDate,
			maturity,
			QuoteType::OIS,
			bid,
			ask,			
			businessDayConvention),
			fixedAccrualFrequency_(fixedAccrualFrequency),
			index_(std::move(index)),
			fixedLegDayCounter_(fixedLegDayCounter),
			floatingLegDayCounter_(floatingLegDayCounter),
			fixedConvention_(fixedConvention),
			floatingConvention_(floatingConvention),
			fixedPaymentFrequency_(fixedPaymentFrequency),
			floatingPaymentFrequency_(floatingPaymentFrequency),
			maturityTenor_(maturityTenor)

		{
			if (!index_)
			{
				throw std::invalid_argument("OISQuote: overnight index cannot be null.");
			}
		}
		const Period& fixedAccrualFrequency() const { return fixedAccrualFrequency_; }
		const Period& fixedPaymentFrequency() const { return fixedPaymentFrequency_; }
		const Period& floatingPaymentFrequency() const { return floatingPaymentFrequency_; }
		const DayCounter& fixedLegDayCounter() const { return fixedLegDayCounter_; };
		const DayCounter& floatingLegDayCounter() const { return floatingLegDayCounter_; }
		const DayCounter::DayCountConvention fixedConvention() const { return fixedConvention_; }
		const DayCounter::DayCountConvention floatingConvention() const { return floatingConvention_; }
		const Period& maturityTenor() const { return maturityTenor_; }

		
		const std::shared_ptr<const OvernightIndex>& index() const
		{
			return index_;
		}
	private:
		Period fixedAccrualFrequency_;
		std::shared_ptr<const OvernightIndex> index_;
		Period fixedPaymentFrequency_;
		Period floatingPaymentFrequency_;
		DayCounter::DayCountConvention fixedConvention_;
		DayCounter::DayCountConvention floatingConvention_;
		DayCounter fixedLegDayCounter_;
		DayCounter floatingLegDayCounter_;
		Period maturityTenor_;
	};
}
