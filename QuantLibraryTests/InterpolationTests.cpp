#include "pch.h"
#include "CppUnitTest.h"
#include "InterestRateIndexes/OvernightIndex.h"
#include "Curves/Interpolation.h"
#include "InterestRateIndexes/ESTR.h"
#include "Instruments/FixedLeg.h"
#include "Core/Date.h"
#include "Core/Calendar.h"
#include "Core/DayCounter.h"
#include "Core/Schedule.h"
#include "Core/Period.h"
#include "Core/BusinessDayConvention.h"
#include "Core/TARGETCalendar.h"
#include <memory>
#include <string>
#include <stdexcept>
//#include <gtest/gtest.h>
#include <cmath>
#include <vector>
using namespace Microsoft::VisualStudio::CppUnitTestFramework;
using namespace Quant;
namespace QuantLibraryTests
{
    TEST_CLASS(InterpolationTest)
    {
    public:
        TEST_METHOD(LogInterpolation)

        {

            const Date referenceDate(19, 10, 2026);
            const Date date1= referenceDate.addPeriod(Period{ 1,UnitPeriod::Y });
            const Date date2= referenceDate.addPeriod(Period{ 2,UnitPeriod::Y });
         
            const DayCounter dayCounter;
            const auto convention =
                DayCounter::DayCountConvention::Actual360;
            std::vector<CurvePoint> points{
                CurvePoint(referenceDate, 0.0, 1.0000),
                CurvePoint(date1, dayCounter.yearFraction(referenceDate, date1, convention), 0.98),
                CurvePoint(date2, dayCounter.yearFraction(referenceDate, date2, convention), 0.95)};

            const Curve curve(points, referenceDate, dayCounter, convention);

            const double t6M = dayCounter.yearFraction(
                referenceDate,
                referenceDate.addPeriod(Period{ 6, UnitPeriod::M }),
                convention
            );
            const double t1Y = dayCounter.yearFraction(
                referenceDate,
                date1,
                convention
            );
            const double expectedDF1 = std::exp(
                std::log(0.98) * (t6M / t1Y)
            );
            
            double DF1=Interpolation::logLinear(curve, referenceDate.addPeriod(Period{ 6,UnitPeriod::M }));

            Assert::AreEqual(expectedDF1, DF1, 1e-10);

        }
    };
}