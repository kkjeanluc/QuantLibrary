#pragma once
#include "Core/Schedule.h"
#include "Core/DayCounter.h"
#include "CashFlow.h"
#include <vector>

namespace Quant
{
	class FixedLeg
	{
	public:
		FixedLeg(const Schedule& schedule, double fixedRate, const DayCounter& dayCounter, DayCounter::DayCountConvention dayCountConvention);
		const Schedule& schedule() const;
		const DayCounter& dayCounter() const;
		double fixedRate() const;
		CashFlow coupon(double nominal, const Date& startDate, const Date& endDate, const Date& paymentDate) const;
		std::vector<CashFlow> coupons(double nominal) const;

	private:
		Schedule schedule_;
		double fixedRate_;
		DayCounter dayCounter_;
		DayCounter::DayCountConvention dayCountConvention_;
	};
}