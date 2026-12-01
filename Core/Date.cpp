#include "Date.h"
#include "Weekdays.h"
#include <stdexcept>
#include <ctime>
namespace Quant 
{
	Date::Date(int day, int month, int year) :
		 day_(day),
		 month_(month),
		 year_(year)
	{
		if (month < 1 || month>12)
		{
			throw std::invalid_argument("Invalid month");
		}
		if (year < 1900 || year > 2100)
		{
			throw std::invalid_argument("Invalid year");
		}
		if (day<1 || day>daysInMonth())
		{
			throw std::invalid_argument("Invalid day");
		}
	}

	Date Date::easterSunday(int year)
	{
		int a = year % 19;
		int b = year / 100;
		int c = year % 100;
		int d = b / 4;
		int e = b % 4;
		int f = (b + 8) / 25;
		int g = (b - f + 1) / 3;
		int h = (19 * a + b - d - g + 15) % 30;
		int i = c / 4;
		int k = c % 4;
		int l = (32 + 2 * e + 2 * i - h - k) % 7;
		int m = (a + 11 * h + 22 * l) / 451;

		int month = (h + l - 7 * m + 114) / 31;
		int day = ((h + l - 7 * m + 114) % 31) + 1;

		return Date(day, month, year);
	}

	Date Date::today()
	{
		std::time_t now = std::time(nullptr);

		std::tm localDate;
		localtime_s(&localDate, &now);

		return Date(
			localDate.tm_mday,
			localDate.tm_mon + 1,
			localDate.tm_year + 1900
		);
	}
	long Date::operator -(const Date& d1) const
	{
		return (serialNumber() - d1.serialNumber());
	};
	Date Date::operator+(int days) const
	{
		Date result = *this;

		for (int i = 0; i < days; ++i)
		{
			++result.day_;

			if (result.day_ > result.daysInMonth())
			{
				result.day_ = 1;
				++result.month_;

				if (result.month_ > 12)
				{
					result.month_ = 1;
					++result.year_;
				}
			}
		}



		return result;
	}
	Date Date::operator-(int days) const
	{
		Date result = *this;

		for (int i = 0; i < days; ++i)
		{
			--result.day_;

			if (result.day_ < 1)
			{
				--result.month_;

				if (result.month_ < 1)
				{
					result.month_ = 12;
					--result.year_;
				}

				result.day_ = result.daysInMonth();
			}
		}

		return result;
	}

	int Date::daysInMonth() const
	{
		switch (month_)
		{
		case 2:
			return isLeapYear() ? 29 : 28;
		case 4:
		case 6:
		case 9:
		case 11:
			return 30;
		default:
			return 31;
		}
	}

	bool Date::isEndOfMonth() const
	{
		return day_ == daysInMonth();
	};

	bool Date::operator <(const Date& d1) const
	{
		return serialNumber() < d1.serialNumber();
		
	};
	Date Date::endOfMonth() const
	{
		return Date(daysInMonth(), month_, year_);
	}

	Weekday Date::weekday() const
	{
			int d = Date::day();
			int m = Date::month();
			int y = Date::year();

			if (m < 3)
			{
				m += 12;
				--y;
			}

			int K = y % 100;
			int J = y / 100;

			int h =
				(d
					+ (13 * (m + 1)) / 5
					+ K
					+ K / 4
					+ J / 4
					+ 5 * J) % 7;

			switch (h)
			{
			case 0: return Weekday::Saturday;
			case 1: return Weekday::Sunday;
			case 2: return Weekday::Monday;
			case 3: return Weekday::Tuesday;
			case 4: return Weekday::Wednesday;
			case 5: return Weekday::Thursday;
			case 6: return Weekday::Friday;
			}

			throw std::runtime_error("Invalid weekday");
	}	

	long Date::serialNumber() const
	{
		int a = (14 - month_) / 12;
		int y = year_ + 4800 - a;
		int m = month_ + 12 * a - 3;

		return day_
			+ (153 * m + 2) / 5
			+ 365 * y
			+ y / 4
			- y / 100
			+ y / 400
			- 32045;
	};
	int Date::day() const
	{
		return day_;
	}
	int Date::month() const
	{
		return month_;
	}

	int Date::year() const
	{
		return year_;
	}
	bool Date::isLeapYear() const
	{
		return (year_ % 400 == 0) || (year_ % 4 == 0 && year_ % 100 != 0);
	}

	bool Date::operator==(const Date& d) const
	{
		return day_ == d.day_ &&
			month_ == d.month_ &&
			year_ == d.year_;
	}
	bool Date::operator!=(const Date& other) const
	{
		return !(*this == other);
	}
	Date Date::addPeriod(const Period& period) const
	{

		switch (period.periodicity())
		{
		case UnitPeriod::D:
			return *this + period.length();

		case UnitPeriod::W:
			return *this + 7 * period.length();

		case UnitPeriod::M:
		case UnitPeriod::Y:
		{
			int monthsToAdd = period.length();

			if (period.periodicity() == UnitPeriod::Y)
			{
				monthsToAdd *= 12;
			}

			int totalMonths =
				(year_ * 12 + (month_ - 1)) + monthsToAdd;

			int targetYear = totalMonths / 12;
			int targetMonth = totalMonths % 12 + 1;

			Date targetDate(1, targetMonth, targetYear);

			int targetDay = day_;
			if (targetDay > targetDate.daysInMonth())
			{
				targetDay = targetDate.daysInMonth();
			}

			return Date(targetDay, targetMonth, targetYear);
		}
		}

		throw std::invalid_argument("Invalid period unit");
	}
	Date Date::withdrawPeriod(const Period& period) const 
	{
		switch (period.periodicity())
		{
		case UnitPeriod::D:
			return *this - period.length();

		case UnitPeriod::W:
			return *this - 7 * period.length();

		case UnitPeriod::M:
		case UnitPeriod::Y:
		{
			int monthsToWithdraw = period.length();

			if (period.periodicity() == UnitPeriod::Y)
			{
				monthsToWithdraw *= 12;
			}

			int totalMonths =
				(year_ * 12 + (month_ - 1)) - monthsToWithdraw;

			int targetYear = totalMonths / 12;
			int targetMonth = totalMonths % 12 + 1;

			Date targetDate(1, targetMonth, targetYear);

			int targetDay = day_;
			if (targetDay > targetDate.daysInMonth())
			{
				targetDay = targetDate.daysInMonth();
			}

			return Date(targetDay, targetMonth, targetYear);
		}
		}

		throw std::invalid_argument("Invalid period unit");
	}
}