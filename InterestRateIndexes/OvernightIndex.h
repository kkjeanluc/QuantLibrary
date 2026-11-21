#pragma once
#include "InterestRateIndex.h"
#include <string>
#include <memory>
namespace Quant 
{
class OvernightIndex : public InterestRateIndex
{
public:
	OvernightIndex(
		const std::string& name,
		const std::string& currency,
		const DayCounter& dayCounter,
		DayCounter::DayCountConvention convention,
		std::shared_ptr< const Calendar> calendar,
		int fixingDays);

	int fixingDays() const;
private:
	int fixingDays_;

};
}
