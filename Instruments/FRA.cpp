#include "FRA.h"
#include <utility>
#include <stdexcept>
namespace Quant
{
	FRA::FRA(const Date& accrualStartDate,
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
		const Curve& forwardCurve,
		const Curve& discountCurve):
		Instrument(startDate, maturityDate, nominal, name),
		accrualStartDate_(accrualStartDate),
		marketRate_(marketRate),
		dayCounter_(dayCounter),
		calendar_(std::move(calendar)),
		fixingDays_(fixingDays),
		businessDayConvention_(businessDayConvention),
		dayCountConvention_(dayCountConvention),
		forwardCurve_(forwardCurve),
		discountCurve_(discountCurve)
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
	const Date& FRA::accrualStartDate() const
	{
		return accrualStartDate_;
	}

	Date FRA::adjustedStartDate() const
	{
		return calendar_->adjust(startDate(), businessDayConvention_);
	}
	Date FRA::adjustedMaturityDate() const
	{
		return calendar_->adjust(maturityDate(), businessDayConvention_);
	}
	Date FRA::adjustedAccrualStartDate() const
	{
		return calendar_->adjust(accrualStartDate_, businessDayConvention_);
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
			adjustedStartDate(),
			adjustedMaturityDate(),
			dayCountConvention_);
	}
	double FRA::forwardRate() const
	{
		const double dfStart = forwardCurve_.discountFactor(
			adjustedAccrualStartDate());

		const double dfEnd = forwardCurve_.discountFactor(
			adjustedMaturityDate());

		const double alpha = yearFraction();

		return (dfStart / dfEnd - 1.0) / alpha;
	}
	const double FRA::npv() const
	{
		const double alpha = yearFraction();
		const double forward = forwardRate();

		const double settlement =
			nominal() * (forward - marketRate_) * alpha
			/ (1.0 + forward * alpha);

		return discountCurve_.discountFactor(adjustedAccrualStartDate())
			* settlement;
	}
}