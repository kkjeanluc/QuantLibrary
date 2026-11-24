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

		std::vector<CurvePoint> points{ CurvePoint(referenceDate_, 0.0, 1.0000) };
		Curve curve{ points,referenceDate_ , dayCounter_, convention_ };

		for (auto& quote : oisQuotes)
		{
			
			TARGETCalendar calendar;

			Schedule scheduleFixLeg{quote->quoteStartDate(),quote->quoteMaturity(),quote->fixedAccrualFrequency(),calendar,quote->businessDayConvention()};
			Schedule scheduleFloatLeg{ quote->quoteStartDate(),quote->quoteMaturity(),quote->floatingPaymentFrequency(),calendar,quote->businessDayConvention()};



			OISHelper helper{ *quote,curve, dayCounter_,convention_,scheduleFixLeg, scheduleFloatLeg };		
		

			curve.addPoint(helper.curvePoint());
		}
		return curve;
	}
}