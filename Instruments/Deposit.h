#pragma once
#include "Instrument.h"
#include "Core/Date.h"
#include "Core/Calendar.h"
#include "Core/DayCounter.h"
#include "Core/BusinessDayConvention.h"
#include "Curves/Curve.h"
#include <memory>
namespace Quant
{
	class Deposit:public Instrument
	{public:
		Deposit(const Date& startDate,
			const Date& maturityDate,
			double nominal,
			const std::string& name,
			double marketRate,
			const DayCounter& dayCounter,
			std::shared_ptr<const Calendar> calendar,
			int fixingDays,
			BusinessDayConvention businessDayConvention,
			DayCounter::DayCountConvention dayCountConvention,
			const Curve& discountCurve);
		double marketRate() const;
		const DayCounter& dayCounter() const;
		std::shared_ptr<const Calendar> calendar() const;
		int fixingDays() const;
		BusinessDayConvention businessDayConvention() const;
		std::string type() const override;
		DayCounter::DayCountConvention dayCountConvention() const;
		double yearFraction() const;
		 Date adjustedStartDate() const;
		 Date adjustedMaturityDate() const;
		const double npv() const;
	private:
		double marketRate_;
		DayCounter dayCounter_;
		std::shared_ptr<const Calendar> calendar_;
		int fixingDays_;
		BusinessDayConvention businessDayConvention_;
		DayCounter::DayCountConvention dayCountConvention_;
		Curve discountCurve_;

	};
}
