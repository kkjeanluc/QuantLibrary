
#include "pch.h"
#include "CppUnitTest.h"
#include "Instruments/FRA.h"
#include "Market/Helpers/FRAHelper.h"
#include "Curves/Curve.h"
#include "Core/Date.h"
#include "Core/DayCounter.h"
//#include "Core/Calendar.h"
#include "Core/TARGETCalendar.h"
#include <cmath>
#include <memory>
#include <vector>

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

namespace QuantLibraryTests
{
    using namespace Quant;

    TEST_CLASS(FRAHelperTests)
    {
    public:
/*
        TEST_METHOD(DiscountFactor_WhenStartDFExists_ReturnsExpectedDF)
        {
            // Objects creation
            const Date referenceDate(5, 1, 2026);
            const Date startDate(5, 7, 2026);
            const Date maturityDate(5, 1, 2027);
            const double startDF = 0.98;
            const double marketRate = 0.04;
            const DayCounter dayCounter;                          
            std::shared_ptr<const Calendar> calendar =std::make_shared<TARGETCalendar>();

            const double startTime = dayCounter.yearFraction(
                referenceDate,
                startDate,
                DayCounter::DayCountConvention::Actual365);

            const double maturityTime = dayCounter.yearFraction(
                referenceDate,
                maturityDate,
                DayCounter::DayCountConvention::Actual365);

            std::vector<CurvePoint> points{
                CurvePoint{ startDate, startTime, startDF }
            };

            const Curve curve(points, referenceDate);
            const FRA fra(
                referenceDate,
                startDate,
                maturityDate,
                1000000.0,
                "Test FRA",
                marketRate,
                dayCounter,
                calendar,
                0,
                BusinessDayConvention::Unadjusted,
                DayCounter::DayCountConvention::Actual360);

            const FRAHelper helper(fra, curve);

            // Act
            const CurvePoint result = helper.curvePoint(
                dayCounter,
                DayCounter::DayCountConvention::Actual365);

            // Assert
            const double alpha = fra.yearFraction();

            const double expectedDF =
                startDF / (1.0 + marketRate * alpha);

            Assert::AreEqual(
                maturityTime,
                result.time,
                1e-10,
                L"Incorrect maturity time.");

            Assert::AreEqual(
                expectedDF,
                result.value,
                1e-10,
                L"Incorrect FRA discount factor.");

            Assert::IsTrue(
                std::isfinite(result.value),
                L"Discount factor must be finite.");

            Assert::IsTrue(
                result.value > 0.0,
                L"Discount factor must be positive.");
        }
        */
        TEST_METHOD(DiscountFactor_WhenStartDFDoesNotExist_UsesLogLinearInterpolation)
        {
            // Objects creation
            const Date referenceDate(5, 1, 2026);

            const Date point1Date(5, 4, 2026);
            const Date startDate(5, 7, 2026);
            const Date point2Date(5, 10, 2026);
            const Date maturityDate(5, 1, 2027);
            const Period startPeriod{ 6,UnitPeriod::M };
            const Period maturityPeriod{ 1,UnitPeriod::Y };

            const double df1 = 0.99;
            const double df2 = 0.96;
            const double marketRate = (0.02+0.03)/2.0;

            const DayCounter dayCounter;

            std::shared_ptr<const Calendar> calendar =
                std::make_shared<TARGETCalendar>();

            const auto convention =
                DayCounter::DayCountConvention::Actual365;

            const double time1 = dayCounter.yearFraction(
                referenceDate, point1Date, convention);

            const double time2 = dayCounter.yearFraction(
                referenceDate, point2Date, convention);

            const double startTime = dayCounter.yearFraction(
                referenceDate, startDate, convention);

            const double maturityTime = dayCounter.yearFraction(
                referenceDate, maturityDate, convention);

            const std::vector<CurvePoint> points{
                CurvePoint{ point1Date, time1, df1 },
                CurvePoint{ point2Date, time2, df2 }
            };

            const Curve curve(points, referenceDate, dayCounter, convention);

            const FRAQuote fra(
                referenceDate,
                startDate,
                maturityDate,
                0.02,
                0.03,
                "EURIBOR3M",
                dayCounter,
                DayCounter::DayCountConvention::Actual360, 
                BusinessDayConvention::ModifiedFollowing, startPeriod, maturityPeriod);

            const FRAHelper helper(fra, curve);

            // Act
            const CurvePoint result = helper.curvePoint();
                

            // Expected log-linear interpolation at startTime
            const double weight =
                (startTime - time1) / (time2 - time1);

            const double expectedStartDF = std::exp(
                std::log(df1)
                + weight * (std::log(df2) - std::log(df1)));

            const double expectedMaturityDF =
                expectedStartDF / (1.0 + marketRate * fra.yearFraction());

            // Assert
            Assert::AreEqual(
                expectedStartDF / (1.0 + marketRate * fra.yearFraction()),//.dayCounter().yearFraction(fra.quoteStartDate(), fra.quoteMaturity(), fra.convention())),
                result.value,
                1e-10,
                L"FRA discount factor should use log-linear interpolation.");

            Assert::AreEqual(
                maturityTime,
                result.time,
                1e-10,
                L"Incorrect FRA maturity time.");

            Assert::IsTrue(
                result.value > 0.0 && std::isfinite(result.value),
                L"FRA discount factor must be finite and positive.");
        }

    };
}
