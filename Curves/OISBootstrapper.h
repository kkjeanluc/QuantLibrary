#pragma once
#include "Bootstrapper.h"
#include "Market/Helpers/OISHelper.h"
#include "Core/DayCounter.h"
#include <algorithm>
namespace Quant
{
	class OISBootstrapper : public Bootstrapper 
	{

		public:
			OISBootstrapper(const std::vector<std::shared_ptr<const MarketQuote>>& marketQuotes,
				const Date& referenceDate,const DayCounter& dayCounter, DayCounter::DayCountConvention convention);
			Curve curveBuilder() const override;
	private:
		Date referenceDate_;
		DayCounter dayCounter_;
		DayCounter::DayCountConvention convention_;
		const std::vector<std::shared_ptr<const MarketQuote>>& marketQuotes_;
	};
}
