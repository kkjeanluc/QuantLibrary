#include "OvernightIndex.h"
#include <memory>
namespace Quant
{
	OvernightIndex::OvernightIndex(
		const std::string& name,
		const std::string& currency,
		const DayCounter& dayCounter,
		DayCounter::DayCountConvention convention,
		std::shared_ptr< const Calendar> calendar,
		int fixingDays) :InterestRateIndex(name,
			currency,
			dayCounter,
			convention,
			calendar),
		fixingDays_(fixingDays) 
	{
	}
	int OvernightIndex::fixingDays() const
	{
		return fixingDays_;
	}

};