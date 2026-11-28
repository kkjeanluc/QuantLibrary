#include "FloatingLeg.h"
#include"CashFlow.h"
#include "InterestRateIndexes/InterestRateIndex.h"
#include "Curves/Interpolation.h"
#include <memory>
#include <stdexcept>
#include <cmath>
#include <utility>
namespace Quant
{
	FloatingLeg::FloatingLeg(const Schedule& schedule,
		const DayCounter& dayCounter,
		DayCounter::DayCountConvention dayCountConvention,
		std::shared_ptr<const IBORIndex> index,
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
	const IBORIndex& FloatingLeg::index() const { return *index_; } 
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

	double FloatingLeg::projectFloatingRate(const Date& startDate, const Date& endDate, const Curve& forwardCurve) const
	{

			const double dfStart = Interpolation::logLinear(
				forwardCurve,
				startDate
			);

			const double dfEnd = Interpolation::logLinear(
				forwardCurve,
				endDate
			);

			if (dfStart <= 0.0 || dfEnd <= 0.0) {
				throw std::runtime_error(
					"FloatingLeg: discount factors must be positive."
				);
			}
		
			const double alpha = dayCounter_.yearFraction(
				startDate,
				endDate,
				dayCountConvention_
			);

			if (!std::isfinite(alpha) || alpha <= 0.0)
			{
				throw std::runtime_error(
					"FloatingLeg: invalid accrual period."
				);
			}

			return (dfStart / dfEnd - 1.0) / alpha;

	}


}