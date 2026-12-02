#include "Deposit.h"
#include <utility>
#include <stdexcept>
#include "Curves/Interpolation.h"
#include <cmath>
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
		DayCounter::DayCountConvention dayCountConvention,
		const Curve& discountCurve):
		Instrument(startDate, maturityDate, nominal, name),
		marketRate_(marketRate),
		dayCounter_(dayCounter),
		calendar_(std::move(calendar)),
		fixingDays_(fixingDays),
		businessDayConvention_(businessDayConvention),
		dayCountConvention_(dayCountConvention),
		discountCurve_( discountCurve)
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
		if (discountCurve_.curve().empty())
		{
			throw std::invalid_argument(
				"Discount factors curve is empty.");
		}
		if (!std::isfinite(marketRate_))
			throw std::invalid_argument("Deposit: market rate must be finite.");

		if (nominal <= 0.0)
			throw std::invalid_argument("Deposit: nominal must be positive.");
	}
	 Date Deposit::adjustedStartDate() const
	{
		return calendar_->adjust(startDate(), businessDayConvention_);
	}
	 Date Deposit::adjustedMaturityDate() const
	{
		return calendar_->adjust(maturityDate(), businessDayConvention_);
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
			adjustedStartDate(),//calendar_->adjust(startDate(), businessDayConvention_),
			adjustedMaturityDate(),//calendar_->adjust(maturityDate(), businessDayConvention_),
			dayCountConvention_);
	}
	
	const double Deposit::npv() const
	{
		
		const double alpha = yearFraction();

		const double startDF = discountCurve_.discountFactor(adjustedStartDate());
		const double endDF = discountCurve_.discountFactor(adjustedMaturityDate());

		const double cashFlow = nominal() * (1.0 + marketRate_ * alpha);

		return endDF * cashFlow - startDF * nominal();

	
	}
}