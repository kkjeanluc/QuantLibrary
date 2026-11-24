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
		OISQuote(const Date& dateQuote, const Date& startDate, const Date& maturity, double bid, double ask,
			const Period& fixedAccrualFrequency, std::shared_ptr<const OvernightIndex> index, const DayCounter& dayCounter,
			DayCounter::DayCountConvention convention, BusinessDayConvention businessDayConvention, const Period& fixedPaymentFrequency, const Period& floatingPaymentFrequency ):
		MarketQuote(dateQuote,
			startDate,
			maturity,
			QuoteType::OIS,
			bid,
			ask,
			dayCounter,
			convention, businessDayConvention),
			fixedAccrualFrequency_(fixedAccrualFrequency),
			index_(std::move(index)),
			convention_(convention),
			fixedPaymentFrequency_(fixedPaymentFrequency),
			floatingPaymentFrequency_(floatingPaymentFrequency)

		{
			if (!index_)
			{
				throw std::invalid_argument("OISQuote: overnight index cannot be null.");
			}
		}
		const Period& fixedAccrualFrequency() const { return fixedAccrualFrequency_; }
		DayCounter::DayCountConvention convention() const  { return convention_; }
		const Period& fixedPaymentFrequency() const { return fixedPaymentFrequency_; }
		const Period& floatingPaymentFrequency() const { return floatingPaymentFrequency_; }
		
		const std::shared_ptr<const OvernightIndex>& index() const
		{
			return index_;
		}
	private:
		Period fixedAccrualFrequency_;
		std::shared_ptr<const OvernightIndex> index_;
		DayCounter::DayCountConvention convention_;
		Period fixedPaymentFrequency_;
		Period floatingPaymentFrequency_;
	};
}
