#include "IBORIndex.h"
#include "Core/Period.h"
namespace Quant
{
	IBORIndex::IBORIndex(
		const std::string& name,
		const std::string& currency,
		const DayCounter& dayCounter,
		DayCounter::DayCountConvention convention,
		std::shared_ptr< const Calendar> calendar,
		int fixingDays,
		const Period& tenor): InterestRateIndex (
			name,
			currency,
			dayCounter,
			convention,
			calendar),
			fixingDays_(fixingDays),
			tenor_(tenor) { }

	int IBORIndex::fixingDays() const
	{
		return fixingDays_;
	}

	const Period& IBORIndex::tenor() const
	{
		return tenor_;
	}
}