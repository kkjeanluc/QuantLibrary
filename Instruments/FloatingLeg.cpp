#include "FloatingLeg.h"
#include"CashFlow.h"
#include "InterestRateIndexes/InterestRateIndex.h"
#include <memory>
#include <stdexcept>
#include <utility>
namespace Quant
{
	FloatingLeg::FloatingLeg(const Schedule& schedule,
		const DayCounter& dayCounter,
		DayCounter::DayCountConvention dayCountConvention,
		std::shared_ptr<const InterestRateIndex> index,
		double spread):
		schedule_(schedule),
		index_(std::move(index)),
		dayCounter_(dayCounter),
		dayCountConvention_(dayCountConvention),
		spread_(spread)
	{
		if (!index_)
		{
			throw std::invalid_argument(
				"FloatingLeg: index must not be null"
			);
		}
	}

	const Schedule& FloatingLeg::schedule() const { return schedule_; }
	const DayCounter& FloatingLeg::dayCounter() const { return dayCounter_; }
	const InterestRateIndex& FloatingLeg::index() const { return *index_; } 
	double FloatingLeg::spread() const { return spread_; }
	CashFlow FloatingLeg::coupon(double nominal, const Date& startDate, const Date& endDate, const Date& paymentDate, double floatingRate)  const
	{
		double couponAmount = nominal * (floatingRate + spread_) * dayCounter_.yearFraction(startDate, endDate, dayCountConvention_);

		return CashFlow{
			startDate,
			endDate,
			paymentDate,
			floatingRate, //Only the index rate is stocked not the spread
			couponAmount
		};

	}
	std::vector<CashFlow> FloatingLeg::coupons(double nominal, const std::vector<double>& floatingRates) const
	{
		
		const auto& dates = schedule_.adjustedDates();
		if (dates.size() < 2)
		{
			return {};
		}

		const std::size_t numberOfPeriods = dates.size() - 1;

		if (floatingRates.size() != numberOfPeriods)
		{
			throw std::invalid_argument(
				"FloatingLeg::coupons: number of rates must match number of periods"
			);
		}
		std::vector<CashFlow> cashFlows;
		cashFlows.reserve(numberOfPeriods);

		for (std::size_t i = 0; i < numberOfPeriods; ++i)
		{
			cashFlows.push_back(
				coupon(
					nominal,
					dates[i],
					dates[i + 1],
					dates[i + 1],
					floatingRates[i]
				)
		
			);
		}
		return cashFlows;
	}
}