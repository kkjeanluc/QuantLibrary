#pragma once
#include "Date.h"
#include "BusinessDayConvention.h"
namespace Quant 
{
	class Calendar
	{
	public:
		
		virtual ~Calendar() = default;
		 bool isBusinessDay(const Date& date) const;	
		 Date adjust(const Date& date, BusinessDayConvention convention) const;
	protected:
		 bool isWeekend(const Date& date) const;
		 virtual bool isHoliday(const Date& date) const = 0;		 
			
	};
}
