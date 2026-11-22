#include "FixedLeg.h"
#include"CashFlow.h"
namespace Quant
{
	FixedLeg::FixedLeg(const Schedule& schedule, double fixedRate, const DayCounter& dayCounter, DayCounter::DayCountConvention dayCountConvention):
		schedule_(schedule),
		fixedRate_(fixedRate),
		dayCounter_(dayCounter),
		dayCountConvention_(dayCountConvention)
	{}

	const Schedule& FixedLeg::schedule() const { return schedule_; }
	const DayCounter& FixedLeg::dayCounter() const { return dayCounter_; }
	double FixedLeg::fixedRate() const { return fixedRate_; }
	CashFlow FixedLeg::coupon(double nominal, const Date& startDate, const Date& endDate, const Date& paymentDate) const
	{
		 double couponAmount= nominal* fixedRate_ * dayCounter_.yearFraction(startDate, endDate, dayCountConvention_);

		 return CashFlow{
			 startDate,
			 endDate,
			 paymentDate,
			 fixedRate_,
			 couponAmount
		 };
		 
	}


	std::vector<CashFlow> FixedLeg::coupons(double nominal) const
	{
		const auto& dates = schedule_.adjustedDates();

		if (dates.size() < 2)
		{
			return {};
		}

		const std::size_t numberOfPeriods = dates.size() - 1;

		std::vector<CashFlow> cashFlows;
		cashFlows.reserve(numberOfPeriods);

		for (std::size_t i = 0; i < numberOfPeriods; ++i)
		{
			cashFlows.push_back(
				coupon(nominal, dates[i], dates[i + 1], dates[i + 1])
			);
		}

		return cashFlows;
	}

}