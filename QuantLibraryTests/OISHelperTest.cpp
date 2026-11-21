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

using namespace Microsoft::VisualStudio::CppUnitTestFramework;
using namespace Quant;

namespace QuantLibraryTests
{
	TEST_CLASS(OISHelperTest)
	{
	public:
		TEST_METHOD(CurpointConstrutionwithaSwapofOneCoupon)
		{
			 

			const Date referenceDate(19, 10, 2026);			
			Period tenor{ 1,UnitPeriod::W };
			const Date startDate(20, 10, 2026);
			const Date dateQuote(21, 10, 2026);
			const Date endDate(22, 10, 2026);
			const DayCounter dayCounter;
			DayCounter::DayCountConvention convention =DayCounter::DayCountConvention::Actual360;		
			std::shared_ptr<OvernightIndex> estr = std::make_shared<ESTR>(dayCounter, convention);
			std::shared_ptr<Calendar> calendar = std::make_shared<TARGETCalendar>();

			OISQuote oIS{ dateQuote, startDate,endDate,0.03,0.04,tenor,estr,dayCounter,convention,tenor};
			Schedule scheduleFixed{startDate,endDate,tenor,*calendar,BusinessDayConvention::Following,DateGenerationRule::Forward};
			Schedule scheduleFloating{startDate,endDate,tenor,*calendar,BusinessDayConvention::Following,DateGenerationRule::Forward};

			const double dfStart = 1.0;
			const double dfEnd = 0.9990;

			std::vector<CurvePoint> points{
				CurvePoint(referenceDate, 0.0, 1.0000),
				//CurvePoint(endDate, dayCounter.yearFraction(referenceDate, endDate, convention), 0.9990)
			};
			Curve curve{ points,referenceDate };
			OISHelper oISHelper
			{
				oIS,curve,dayCounter,convention,scheduleFixed,scheduleFloating

			};

			CurvePoint point = oISHelper.curvePoint();
					
			Curve calibratedCurve = curve;

			calibratedCurve.addPoint(point);

			FixedLeg fixedLeg{ scheduleFixed ,oIS.mid(),dayCounter ,convention};
			OvernightLeg overnightLeg{ scheduleFloating ,dayCounter ,convention,estr};

			OISSwap swap(fixedLeg, overnightLeg, 1.0, calibratedCurve);

			const double npv = swap.npv(calibratedCurve);

			Assert::IsTrue(
				std::abs(npv) < 1e-10,
				L"OISHelper: calibrated swap NPV should be close to zero."
			);


		}
	};
}