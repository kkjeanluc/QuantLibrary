#include "OvernightIndex.h"
namespace Quant
{
	OvernightIndex::OvernightIndex(
		const std::string& name,
		const std::string& currency,
		const DayCounter& dayCounter,
		std::shared_ptr< const Calendar> calendar,
		int fixingDays) :InterestRateIndex(name,
			currency,
			dayCounter,
			calendar),
		fixingDays_(fixingDays) 
	{
	}
	int OvernightIndex::fixingDays() const
	{
		return fixingDays_;
	}

};