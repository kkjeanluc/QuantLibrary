#pragma once
#include "Date.h"
namespace Quant
{
	class DayCounter
	{
	public:
		enum class DayCountConvention
		{
			Actual360,
			Actual365
		};
		double  actual360(const Date& startDate, const Date& endDate) const;
		double  actual365(const Date& startDate, const Date& endDate) const;
		
		double yearFraction(
			const Date& startDate,
			const Date& endDate,
			DayCountConvention convention) const;
		
	};
}
