#include "IBORBoostrapper.h"
#include "Market/Helpers/IRSHelper.h"
#include "Market/Helpers/DepositRateHelper.h"
#include "Market/Helpers/FRAHelper.h"
#include "Market/Quotes/IRSQuote.h"
#include "Market/Quotes/FRAQuote.h"
#include "Market/Quotes/DepositQuote.h"
#include "Core/Schedule.h"
#include "Core/TARGETCalendar.h"
#include "Core/Calendar.h"
#include <algorithm>
namespace Quant
{


	IBORBootstrapper::IBORBootstrapper(const std::vector<std::shared_ptr<const MarketQuote>>& marketQuotes,
		const Date& referenceDate, const DayCounter& dayCounter, DayCounter::DayCountConvention convention,const Curve& discountCurve) :
		Bootstrapper(marketQuotes),
		marketQuotes_(marketQuotes),
		referenceDate_(referenceDate),
		dayCounter_(dayCounter),
		convention_(convention),
		discountCurve_(discountCurve)

	{
	};


	Curve IBORBootstrapper::curveBuilder() const
	{

		std::vector<std::shared_ptr<const MarketQuote>> marketQuotes= marketQuotes_;

		std::sort(marketQuotes.begin(), marketQuotes.end(),
			[](const auto& a, const auto& b)
			{
				return a->quoteMaturity() < b->quoteMaturity();
			});

		std::vector<CurvePoint> points{ CurvePoint(referenceDate_, 0.0, 1.00000) };
		Curve curve{ points,referenceDate_ , dayCounter_, convention_ };
		TARGETCalendar calendar;
		for (const auto& marketQuote : marketQuotes)
		{
			switch (marketQuote->quoteType())
			{
			case QuoteType::Deposit: {
				auto quote = std::dynamic_pointer_cast<const DepositQuote>(marketQuote);
				if (!quote)
					throw std::invalid_argument("Invalid DepositQuote type.");
				DepositRateHelper helper{ *quote,curve };
				curve.addPoint(helper.curvePoint());
				
				break;
			}							  
			
			case QuoteType::FRA: {
				auto quote = std::dynamic_pointer_cast<const FRAQuote>(marketQuote);
				if (!quote)
					throw std::invalid_argument("Invalid DepositQuote type.");
				FRAHelper helper{ *quote,curve };
				curve.addPoint(helper.curvePoint());

				break;
			}
			case QuoteType::Swap: {
				auto quote = std::dynamic_pointer_cast<const IRSQuote>(marketQuote);
				
				Schedule scheduleFixLeg{ quote->quoteStartDate(),quote->quoteMaturity(),quote->fixedAccrualFrequency(),calendar,quote->businessDayConvention() };
				Schedule scheduleFloatLeg{ quote->quoteStartDate(),quote->quoteMaturity(),quote->floatingPaymentFrequency(),calendar,quote->businessDayConvention() };
				if (!quote)
					throw std::invalid_argument("Invalid DepositQuote type.");
				IRSHelper helper{ *quote,curve,discountCurve_,scheduleFixLeg, scheduleFloatLeg };
				curve.addPoint(helper.curvePoint());
			
				break;
			}
			default:
				throw std::invalid_argument("IBORBootstrapper: non-IBOR quote received.");
			}
		
		}
		return curve;
			
	}
	
}