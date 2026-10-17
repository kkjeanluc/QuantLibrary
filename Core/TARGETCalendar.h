#pragma once
#include "Calendar.h"
namespace Quant 
{ 
	class TARGETCalendar : public Calendar
	{
	public:
		virtual bool isHoliday(const Date& date) const override;

	};
}
