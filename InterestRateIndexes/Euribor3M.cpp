#include "Euribor3M.h"
#include "Core/TARGETCalendar.h"
#include "Core/Period.h"
#include <memory>
namespace  Quant
{
	Euribor3M::Euribor3M(const DayCounter& dayCounter, DayCounter::DayCountConvention convention):
		IBORIndex(
			"Euribor 3M", 
			"EUR", 
			dayCounter,
			convention,
			std::make_shared<TARGETCalendar>(), 
			2,
			Period(3, UnitPeriod::M)) {
	};
}