#pragma once
#include "InterestRateIndex.h"
#include "Core/Period.h"
namespace Quant
{
	class IBORIndex : public InterestRateIndex
	{
	public:
		IBORIndex(
			const std::string& name,
			const std::string& currency,
			const DayCounter& dayCounter,
			DayCounter::DayCountConvention convention,
			std::shared_ptr< const Calendar> calendar,
			int fixingDays,
			const Period& tenor);

		int fixingDays() const;
		const Period& tenor() const;
	private:
		int fixingDays_;
		Period tenor_;
		
	};
}
