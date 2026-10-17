#include "ESTER.h"
#include "Core/TARGETCalendar.h"
namespace Quant 
{
	ESTER::ESTER(const DayCounter& dayCounter) :
		OvernightIndex(
			"ESTER",
			"EUR",
			dayCounter,
			std::make_shared<TARGETCalendar>(),
			1) 
	{
	};
}