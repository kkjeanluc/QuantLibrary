#include "pch.h"
#include "CppUnitTest.h"
#include "Instruments/Deposit.h"
#include "Market/Helpers/DepositRateHelper.h"
#include "InterestRateIndexes/InterestRateIndex.h"
#include "InterestRateIndexes/OvernightIndex.h"
#include "Curves/Interpolation.h"
#include "InterestRateIndexes/ESTR.h"
#include "Instruments/OvernightLeg.h"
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
    TEST_CLASS(OvernightLegTest)
    {
    public:

        TEST_METHOD(OvernightLegTestgeneratingRatePeriods)
        {

            Date startDate(21, 10, 2026);
            Date maturityDate(28, 10, 2026);

            DayCounter dayCounter;
            DayCounter::DayCountConvention convention;
            Period tenor = Period(3, UnitPeriod::M);
            std::shared_ptr<const Calendar> calendar;
            calendar = std::make_shared<TARGETCalendar>();

            Schedule schedule(
                startDate,
                maturityDate,
                tenor,
                *calendar,
                BusinessDayConvention::Following,
                DateGenerationRule::Forward,
                false);
            std::shared_ptr<const OvernightIndex> Index = std::make_shared<ESTR>(dayCounter, convention);

            OvernightLeg overnightLeg(
                schedule,
                dayCounter,
                DayCounter::DayCountConvention::Actual360,
                Index,
                0.0);

            Assert::AreEqual<std::size_t>(
                5,
                overnightLeg.generateRatePeriods(startDate, maturityDate).size()
            );

        }
        TEST_METHOD(OvernightLegTestgeneratingCoupons)

        {

            Date startDate(21, 10, 2026);
            Date maturityDate(15, 10, 2027);
            DayCounter dayCounter;
            DayCounter::DayCountConvention convention= DayCounter::DayCountConvention::Actual360;
            std::vector<CurvePoint> points;
            points.emplace_back(startDate, 0.0, 1.0);
            points.emplace_back(Date(11, 12, 2026), 0.25, 0.995);
            points.emplace_back(Date(21, 4, 2027), 0.5, 0.99);
            points.emplace_back(Date(21, 7, 2027), 0.75, 0.98);
            points.emplace_back(maturityDate, 1.0, 0.97);
            Curve curve(points, startDate, dayCounter, convention);

         
            Period tenor = Period(6, UnitPeriod::M);
            std::shared_ptr<const Calendar> calendar;
            calendar = std::make_shared<TARGETCalendar>();

            Schedule schedule(
                startDate,
                maturityDate,
                tenor,
                *calendar,
                BusinessDayConvention::Following,
                DateGenerationRule::Forward,
                false);
            std::shared_ptr<const OvernightIndex> Index = std::make_shared<ESTR>(dayCounter, convention);

            OvernightLeg overnightLeg(
                schedule,
                dayCounter,
                DayCounter::DayCountConvention::Actual360,
                Index,
                0.0);
            auto coupons = overnightLeg.coupons(100.0, curve);
            Assert::AreEqual<std::size_t>(
                2,
                overnightLeg.coupons(100.0, curve).size()
            );
           
        }
    
        TEST_METHOD(OvernightLegTestProjectRatePeriods)
        {
         
            const Date referenceDate(19, 10, 2026);
            const Date date1(20, 10, 2026);
            const Date date2(21, 10, 2026);
            const Date endDate(22, 10, 2026);

            const DayCounter dayCounter;
            const auto convention =
                DayCounter::DayCountConvention::Actual360;

            const double dfStart = 1.0;
            const double dfEnd = 0.9990;

            std::vector<CurvePoint> points{
    CurvePoint(referenceDate, 0.0, 1.0000),
    CurvePoint(date1, dayCounter.yearFraction(referenceDate, date1, convention), 0.9999),
    CurvePoint(date2, dayCounter.yearFraction(referenceDate, date2, convention), 0.9996),
    CurvePoint(endDate, dayCounter.yearFraction(referenceDate, endDate, convention), 0.9990)
            };

            const Curve curve(points, referenceDate, dayCounter, convention);

            const std::shared_ptr<const Calendar> calendar =
                std::make_shared<TARGETCalendar>();

            const Period tenor(3, UnitPeriod::M);

            const Schedule schedule(
                referenceDate,
                endDate,
                tenor,
                *calendar,
                BusinessDayConvention::Following,
                DateGenerationRule::Forward,
                false
            );

            const std::shared_ptr<const OvernightIndex> index =
                std::make_shared<ESTR>(dayCounter, convention);

            const OvernightLeg overnightLeg(
                schedule,
                dayCounter,
                convention,
                index,
                0.0
            );

            const auto periods =
                overnightLeg.projectRatePeriods(
                    referenceDate,
                    endDate,
                    curve
                );

            Assert::AreEqual(
                std::size_t(3),
                periods.size(),
                L"Le nombre de periodes overnight est incorrect."
            );

            double productOfFactors = 1.0;

            for (const auto& period : periods)
            {
                const double dfStartPeriod =
                    Interpolation::logLinear(
                        curve,
                        period.accrualStartDate
                        
                    );

                const double dfEndPeriod =
                    Interpolation::logLinear(
                        curve,
                        period.accrualEndDate
                        
                    );

                const double expectedRate =
                    (dfStartPeriod / dfEndPeriod - 1.0)
                    / period.yearFraction;

                Assert::AreEqual(
                    expectedRate,
                    period.rate,
                    1e-10,
                    L"Le taux overnight projete est incorrect."
                );

                productOfFactors *=1.0 + period.rate * period.yearFraction;
            }


        }

        
    };
}