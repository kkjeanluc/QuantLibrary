#pragma once
#include "Core/Schedule.h"
#include "Core/DayCounter.h"
#include "CashFlow.h"
#include "InterestRateIndexes/InterestRateIndex.h"
#include <vector>
#include <memory>
namespace Quant 
{
	class FloatingLeg 
	{
	public:
		FloatingLeg(const Schedule& schedule, 
			const DayCounter& dayCounter, 
			DayCounter::DayCountConvention dayCountConvention,
			std::shared_ptr<const InterestRateIndex> index,
			double spread=0.0);
		const Schedule& schedule() const;
		const DayCounter& dayCounter() const;
		const InterestRateIndex& index() const;
		double spread() const;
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
		std::shared_ptr<const InterestRateIndex> index_;
		double spread_;
	};
}
