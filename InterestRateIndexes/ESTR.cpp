#include "ESTR.h"
#include "Core/TARGETCalendar.h"
namespace Quant 
{
	ESTR::ESTR(const DayCounter& dayCounter) :
		OvernightIndex(
			"ESTR",
			"EUR",
			dayCounter,
			std::make_shared<TARGETCalendar>(),
			1) 
	{
	};
}