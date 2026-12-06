#include "OISBootstrapper.h"
#include "Market/Helpers/OISHelper.h"
#include "Market/Quotes/OISQuote.h"
#include "Core/Schedule.h"
#include "Core/TARGETCalendar.h"
#include "Core/Calendar.h"
#include <algorithm>
namespace Quant 
{


	OISBootstrapper::OISBootstrapper(const std::vector<std::shared_ptr<const MarketQuote>>& marketQuotes,
		const Date& referenceDate, const DayCounter& dayCounter, DayCounter::DayCountConvention convention) :
		Bootstrapper(marketQuotes), 
		marketQuotes_(marketQuotes),
		referenceDate_(referenceDate),
		dayCounter_(dayCounter),
		convention_(convention) 
	
	{
	};
	


	Curve OISBootstrapper::curveBuilder() const
	{
		TARGETCalendar calendar;

		std::vector<std::shared_ptr<const OISQuote>> oisQuotes;

		for (const auto& quote : marketQuotes_)
		{
			auto oisQuote =
				std::dynamic_pointer_cast<const OISQuote>(quote);

			if (!oisQuote)
			{
				throw std::invalid_argument(
					"OISBootstrapper: non-OIS quote received."
				);
			}

			oisQuotes.push_back(oisQuote);
		}

		std::sort(oisQuotes.begin(), oisQuotes.end(),
			[](const auto& a, const auto& b)
			{
				return a->quoteMaturity() < b->quoteMaturity();
			});
		
		
		std::vector<CurvePoint> points{ CurvePoint(referenceDate_, 0.0, 1.00000) };
		Curve curve{ points,referenceDate_ , dayCounter_, convention_ };		

		for (auto& quote : oisQuotes)
		{
		
			Date startDate = calendar.adjust(quote->quoteStartDate(),quote->businessDayConvention());
			Date maturityDate = calendar.adjust(quote->quoteMaturity(), quote->businessDayConvention());		

			auto quoteAdj = *quote;
			quoteAdj.setDates(startDate, maturityDate);

			Schedule scheduleFixLeg{ quoteAdj.quoteStartDate(),quoteAdj.quoteMaturity(),quoteAdj.fixedAccrualFrequency(),calendar,quoteAdj.businessDayConvention()};
			Schedule scheduleFloatLeg{ quoteAdj.quoteStartDate(),quoteAdj.quoteMaturity(),quoteAdj.floatingPaymentFrequency(),calendar,quoteAdj.businessDayConvention()};

			OISHelper helper{ quoteAdj,curve,scheduleFixLeg, scheduleFloatLeg };
		

			curve.addPoint(helper.curvePoint());
		}
		return curve;
	}
}