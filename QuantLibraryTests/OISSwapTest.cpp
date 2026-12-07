
#include "pch.h"
#include "CppUnitTest.h"
#include "Instruments/OISSwap.h"
#include "Market/Quotes/OISQuote.h"
#include "Market/Helpers/OISHelper.h"
#include "Curves/Curve.h"
#include "Core/Date.h"
#include "Core/DayCounter.h"
#include "Core/Schedule.h"
#include "Core/TARGETCalendar.h"
#include "InterestRateIndexes/ESTR.h"
#include <cmath>
#include <memory>
#include <vector>
#include <iostream>
#include <exception>
#include <string>

using namespace Microsoft::VisualStudio::CppUnitTestFramework;
using namespace Quant;

namespace QuantLibraryTests
{
	TEST_CLASS(OISSwapTest)
	{
	public:
		TEST_METHOD(OISSwapTest_Rericing)
		{
			
			const Date referenceDate(19, 10, 2026);
			Period tenor{ 1,UnitPeriod::Y };
			const Date startDate(21, 10, 2026);
			const Date dateQuote(19, 10, 2026);
			const Date endDate(21, 10, 2027);
			const DayCounter dayCounter;
			DayCounter::DayCountConvention convention = DayCounter::DayCountConvention::Actual360;
			const BusinessDayConvention businessConvention = BusinessDayConvention::ModifiedFollowing;
			std::shared_ptr<OvernightIndex> estr = std::make_shared<ESTR>(dayCounter, convention);
			std::shared_ptr<Calendar> calendar = std::make_shared<TARGETCalendar>();
			 const Date& adjStartDate = calendar->adjust(startDate, businessConvention);
			 const Date& adjEndDate = calendar->adjust(endDate, businessConvention);
			//OISQuote oIS{ dateQuote, startDate,endDate,0.03,0.04,tenor,estr,dayCounter,convention,tenor,tenor };
			Schedule scheduleFixed{ adjStartDate,adjEndDate,tenor,*calendar,businessConvention,DateGenerationRule::Forward };
			Schedule scheduleFloating{ adjStartDate,adjEndDate,tenor,*calendar,businessConvention,DateGenerationRule::Forward };
			FixedLeg fixedLeg{ scheduleFixed ,0.02,dayCounter ,convention };
			OvernightLeg overnightLeg{ scheduleFloating ,dayCounter ,convention,estr };

			

			std::vector<CurvePoint> points{
				CurvePoint(referenceDate, 0.0, 1.0000),
				CurvePoint(adjStartDate, 2.0 / 360.0, 0.9998888950614998),
				CurvePoint(adjEndDate, 367.0 / 360.0, 0.9798175590441569)
			};
			Curve curve{ points,referenceDate , dayCounter, convention };

			OISSwap oISSwap{ fixedLeg,overnightLeg ,1000000.0,curve };
			oISSwap.fixedLegNPV();
			oISSwap.floatingLegNPV();
			const double npv = oISSwap.npv();

			Assert::AreEqual(
				-202.81329228082905,
				npv,
				1e-8,
				L"OISSwap repricing is not good"
			);
			

		}
	};
}