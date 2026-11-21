#include "ESTR.h"
#include "Core/TARGETCalendar.h"
namespace Quant 
{
	ESTR::ESTR(const DayCounter& dayCounter,DayCounter::DayCountConvention convention):
		OvernightIndex(
			"ESTR",
			"EUR",
			dayCounter,
			convention,
			std::make_shared<TARGETCalendar>(),
			1) 
	{
	};
}