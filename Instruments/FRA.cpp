#include "FRA.h"
#include <utility>
#include <stdexcept>
namespace Quant
{
	FRA::FRA(const Date& initialDate,
		const Date& startDate,
		const Date& maturityDate,
		double nominal,
		const std::string& name,
		double marketRate,
		const DayCounter& dayCounter,
		std::shared_ptr<const Calendar> calendar,
		int fixingDays,
		BusinessDayConvention businessDayConvention,
		DayCounter::DayCountConvention dayCountConvention):
		Instrument(startDate, maturityDate, nominal, name),
		initialDate_(initialDate),
		marketRate_(marketRate),
		dayCounter_(dayCounter),
		calendar_(std::move(calendar)),
		fixingDays_(fixingDays),
		businessDayConvention_(businessDayConvention),
		dayCountConvention_(dayCountConvention)
	{
		if (fixingDays_ < 0)
		{
			throw std::invalid_argument(
				"FRA: fixing days cannot be negative.");
		}
		if (!calendar_)
		{
			throw std::invalid_argument(
				"FRA: calendar cannot be null.");
		}

	}
	const Date& FRA::initialDate() const
	{
		return initialDate_;
	}

	std::string FRA::type() const
	{
		return "FRA";
	}

	double FRA::marketRate() const
	{
		return marketRate_;
	}
	const DayCounter& FRA::dayCounter() const
	{
		return dayCounter_;
	}
	std::shared_ptr<const Calendar> FRA::calendar() const
	{
		return calendar_;
	}
	int FRA::fixingDays() const
	{
		return fixingDays_;
	}
	BusinessDayConvention FRA::businessDayConvention() const
	{
		return businessDayConvention_;
	}
	DayCounter::DayCountConvention FRA::dayCountConvention() const
	{
		return dayCountConvention_;
	}

	double FRA::yearFraction() const
	{
		return dayCounter_.yearFraction(
			startDate(),
			maturityDate(),
			dayCountConvention_);
	}
}