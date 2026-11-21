#include "InterestRateIndex.h"
namespace Quant 

{
	InterestRateIndex::InterestRateIndex(const std::string& name,
		const std::string& currency,
		const DayCounter& dayCounter,
		DayCounter::DayCountConvention convention,
		std::shared_ptr< const Calendar> calendar) :
		name_(name),
		currency_(currency),
		dayCounter_(dayCounter),
		convention_(convention),
		calendar_(calendar) 
	{
	}

	const std::string& InterestRateIndex::currency() const
	{
		return currency_;
	}

	const std::string& InterestRateIndex::name() const
	{
		return name_;
	}

	const DayCounter& InterestRateIndex::dayCounter() const
	{
		return dayCounter_;
	}

	DayCounter::DayCountConvention InterestRateIndex::convention() const
	{
		return convention_;
	}
	 std::shared_ptr< const Calendar> InterestRateIndex::calendar() const
	{
		return calendar_;
	}

}