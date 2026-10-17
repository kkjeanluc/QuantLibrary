#include "Deposit.h"
#include <utility>
#include <stdexcept>
namespace Quant 
{
	Deposit::Deposit(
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
				"Deposit: fixing days cannot be negative.");
		}
		if (!calendar_)
		{
			throw std::invalid_argument(
				"Deposit: calendar cannot be null.");
		}
	
	}
	
	std::string Deposit::type() const 
	{
		return "Deposit";
	}

	double Deposit::marketRate() const
	{
		return marketRate_;
	}
	const DayCounter& Deposit::dayCounter() const
	{
		return dayCounter_;
	}
	std::shared_ptr<const Calendar> Deposit::calendar() const
	{
		return calendar_;
	}
	int Deposit::fixingDays() const
	{
		return fixingDays_;
	}
	BusinessDayConvention Deposit::businessDayConvention() const
	{
		return businessDayConvention_;
	}
	DayCounter::DayCountConvention Deposit::dayCountConvention() const
	{
		return dayCountConvention_;
	}

	double Deposit::yearFraction() const
	{
		return dayCounter_.yearFraction(
			startDate(),
			maturityDate(),
			dayCountConvention_);
	}
}