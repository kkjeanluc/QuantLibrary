#pragma once
#include "Calendar.h"
#include "Date.h"
namespace Quant 
{
	class FranceCalendar : public Calendar
	{
	public:
		bool isHoliday(const Date& date) const override;
		
	private:
		bool isFixedHoliday(const Date& date) const;
	};

}