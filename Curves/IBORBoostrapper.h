#pragma once
#include "Bootstrapper.h"
#include "Market/Helpers/OISHelper.h"
#include "Core/DayCounter.h"
#include <algorithm>
namespace Quant
{
	class IBORBootstrapper : public Bootstrapper
	{

	public:
		IBORBootstrapper(const std::vector<std::shared_ptr<const MarketQuote>>& marketQuotes,
			const Date& referenceDate, const DayCounter& dayCounter, DayCounter::DayCountConvention convention,const Curve& discountCurve);
		Curve curveBuilder() const override;
	private:
		Date referenceDate_;
		DayCounter dayCounter_;
		DayCounter::DayCountConvention convention_;
		const std::vector<std::shared_ptr<const MarketQuote>>& marketQuotes_;
		Curve discountCurve_;
	};
}