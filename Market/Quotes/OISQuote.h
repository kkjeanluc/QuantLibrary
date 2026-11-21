#pragma once
#include "MarketQuote.h"
#include "Core/Period.h"
#include "Core/DayCounter.h"
#include "InterestRateIndexes/OvernightIndex.h"
#include <string>
#include <memory>
#include <stdexcept>

namespace Quant 
{
	class OISQuote: public MarketQuote
	{
	public:
		OISQuote(const Date& dateQuote, const Date& startDate, const Date& maturity, double bid, double ask,
			const Period& tenor, std::shared_ptr<const OvernightIndex> index, const DayCounter& dayCounter, 
			DayCounter::DayCountConvention convention, const Period& paymentFrequency):
		MarketQuote(dateQuote,
			startDate,
			maturity,
			QuoteType::OIS,
			bid,
			ask,
			dayCounter,
			convention),
			tenor_(tenor),
			index_(std::move(index)),
			convention_(convention),
			paymentFrequency_(paymentFrequency)

		{
			if (!index_)
			{
				throw std::invalid_argument("OISQuote: overnight index cannot be null.");
			}
		};
		const Period& tenor() const { return tenor_; }
		const DayCounter::DayCountConvention& convention() const  { return convention_; }
		const Period& paymentFrequency() const { return paymentFrequency_; }
		const std::shared_ptr<const OvernightIndex>& index() const
		{
			return index_;
		}
	private:
		Period tenor_;
		std::shared_ptr<const OvernightIndex> index_;
		DayCounter::DayCountConvention convention_;
		Period paymentFrequency_;
	};
}
