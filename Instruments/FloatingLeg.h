#pragma once
#include "Core/Schedule.h"
#include "Core/DayCounter.h"
#include "Core/Date.h"
#include "Curves/Curve.h"
#include "CashFlow.h"
#include "InterestRateIndexes/IBORIndex.h"
#include <vector>
#include <memory>
namespace Quant 
{
	struct SwapRatePeriod
	{
		Date accrualStartDate;
		Date accrualEndDate;
		double rate;
		double yearFraction;
	};

	class FloatingLeg 
	{
	public:
		FloatingLeg(const Schedule& schedule, 
			const DayCounter& dayCounter, 
			DayCounter::DayCountConvention dayCountConvention,
			std::shared_ptr<const IBORIndex> index,
			double spread=0.0);
		const Schedule& schedule() const;
		const DayCounter& dayCounter() const;
		const IBORIndex& index() const;
		double spread() const;
		double projectFloatingRate (const Date& startDate,const Date& endDate,const Curve& forwardCurve) const;
		CashFlow coupon(double nominal,
			const Date& startDate,
			const Date& endDate,
			const Date& paymentDate,
			double floatingRate) const;
		std::vector<CashFlow> coupons(double nominal,const std::vector<double>& floatingRates) const;
	private:
		Schedule schedule_;
		DayCounter dayCounter_;
		DayCounter::DayCountConvention dayCountConvention_;
		std::shared_ptr<const IBORIndex> index_;
		double spread_;
	};
}
