#pragma once
#include "Weekdays.h"
#include "Period.h"
namespace Quant {
	class Date
	{
	public:
		Date(int day, int month, int year);
		int day() const;
		int month() const;
		int year() const;
		static Date today();
		long operator-(const Date& d1) const;
		Date operator+(int day) const;
		Date operator-(int day) const;
		bool operator<(const Date& d1) const;
		bool operator==(const Date& d) const;
		bool operator!=(const Date& other) const;	
		long serialNumber() const;
		Weekday weekday() const;
		static Date easterSunday(int year);
		Date addPeriod(const Period& period) const;
		Date withdrawPeriod(const Period& period) const;
		bool isEndOfMonth() const;
		Date endOfMonth() const;

	private:
		int day_;
		int month_;
		int year_;
		int daysInMonth() const;
		bool isLeapYear() const;
		
	};


}