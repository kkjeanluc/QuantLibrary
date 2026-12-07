#include "pch.h"
#include "CppUnitTest.h"
#include "Instruments/Deposit.h"
#include "Market/Helpers/DepositRateHelper.h"
#include "Core/Date.h"
#include "Core/Calendar.h"
#include "Core/DayCounter.h"
#include "Core/BusinessDayConvention.h"
#include "Core/TARGETCalendar.h"
#include "Curves/Interpolation.h"
#include <memory>
#include <string>
#include <stdexcept>
using namespace Microsoft::VisualStudio::CppUnitTestFramework;

namespace QuantLibraryTests
{
    TEST_CLASS(DepositTests)
    {
    public:

        TEST_METHOD(ConstructorAndAccessors)
        {
            using namespace Quant;
            Date referenceDate(15, 10, 2026);
            Date startDate(15, 10, 2026);
            Date maturityDate(15, 1, 2027);
            Period maturityPeriod{ 3,UnitPeriod::M };

            DayCounter dayCounter;
            
         
            //std::shared_ptr<const Calendar> calendar;

            // Le calendrier doit être non nul avec les contrôles proposés.
           
            //calendar = std::make_shared<TARGETCalendar>();

            DepositQuote deposit (
                referenceDate,
                startDate,
                maturityDate,
                0.02,
                0.03,
                "EURIBOR3M",
                dayCounter,
                DayCounter::DayCountConvention::Actual360,
                BusinessDayConvention::ModifiedFollowing,
                maturityPeriod
            );


            Assert::AreEqual(
                0.03,
                deposit.ask(),
                1e-10
            );
            auto u = 1.0;


            Assert::AreEqual(
                0.02,
                deposit.bid(),
                1e-12
            );
            
            Assert::AreEqual(
                std::string("EURIBOR3M"),
                deposit.indexName()
            );
            
            Assert::IsTrue(
                QuoteType::Deposit==deposit.quoteType()
            );

            Assert::IsTrue(
                deposit.quoteDate()== referenceDate
            );

            Assert::IsTrue(
                deposit.quoteStartDate() == startDate
            );

            Assert::IsTrue(
                deposit.quoteMaturity() == maturityDate
            );

           
        }
    
        TEST_METHOD(InstrumentPolymorphism)
        {
            using namespace Quant;
            Date referenceDate(15, 10, 2026);
            Date startDate(15, 10, 2026);
            Date maturityDate(15, 1, 2027);
            Period maturityPeriod{3,UnitPeriod::M};
            DayCounter dayCounter;

            std::shared_ptr<const Calendar> calendar =
                std::make_shared<TARGETCalendar>();

            std::unique_ptr<MarketQuote> Quote(
                new   DepositQuote (
                    referenceDate,
                    startDate,
                    maturityDate,
                    0.02,
                    0.03,
                    "EURIBOR3M",
                    dayCounter,
                    DayCounter::DayCountConvention::Actual360,
                    BusinessDayConvention::ModifiedFollowing,
                    maturityPeriod
                )

            );
            Assert::IsTrue(
                QuoteType::Deposit==Quote->quoteType()
            );

        }
        TEST_METHOD(YearFractionActual360)
        {
            using namespace Quant;
            Date referenceDate(1, 1, 2026);
            Date startDate(1, 1, 2026);
            Date maturityDate(31, 1, 2026);
            Period maturityPeriod{ 1,UnitPeriod::M };

            DayCounter dayCounter;
            DayCounter::DayCountConvention convention= DayCounter::DayCountConvention::Actual360;
            std::shared_ptr<const Calendar> calendar =
                std::make_shared<TARGETCalendar>();

            DepositQuote deposit(
                referenceDate,
                startDate,
                maturityDate,
                0.02,
                0.03,
                "EURIBOR3M",
                dayCounter,
                convention, BusinessDayConvention::ModifiedFollowing, maturityPeriod);

            const double expected =
                static_cast<double>(maturityDate - startDate) / 360.0;

            Assert::AreEqual(expected, deposit.yearFraction(), 1e-12);
        }
        TEST_METHOD(DiscountFactor)
        {
            using namespace Quant;
            Date referenceDate(1, 1, 2026);
            Date startDate(31, 1, 2027);
            Date maturityDate(28, 2, 2027);
            Period maturityPeriod{ 1,UnitPeriod::M };
            DayCounter dayCounter;
            DayCounter::DayCountConvention convention = DayCounter::DayCountConvention::Actual360;
            DepositQuote deposit(
                referenceDate,
                startDate,
                maturityDate,
                0.02,
                0.03,
                "EURIBOR3M",
                dayCounter,
                DayCounter::DayCountConvention::Actual360, BusinessDayConvention::ModifiedFollowing, maturityPeriod);

            std::vector<CurvePoint> points =
            {
                { Date(1, 1, 2026), 0.0, 1.00 },
                { Date(1, 1, 2027), 1.0, 0.98 },
                { Date(1, 1, 2028), 2.0, 0.95 }
            };

            Date refDate(1, 1, 2026);
            
            Curve curve (points, refDate, dayCounter, convention);

            DepositRateHelper helper(deposit, curve);
            const double alpha =
                static_cast<double>(maturityDate - startDate) / 360.0;
            const double timeStart =
                dayCounter.yearFraction(
                    refDate,
                    startDate,
                    convention
                );
            const double weight =
                (timeStart - 1.0) / (2.0 - 1.0);
            const double dfStart =
                0.98 * std::pow(0.95 / 0.98, weight);

            const double expected =
                dfStart / (1.0 + alpha * (0.02 + 0.03) / 2.0);

            Assert::AreEqual(expected, helper.discountFactor(), 1e-12);
        }

        TEST_METHOD(LogLinearInterpolation)
        {
            using namespace Quant;

            Date referenceDate(1, 1, 2026);
            DayCounter dayCounter;

            const auto convention =
                DayCounter::DayCountConvention::Actual360;

            std::vector<CurvePoint> points =
            {
                { Date(1, 1, 2026), 0.0, 1.00 },
                { Date(1, 1, 2027), 1.0, 0.98 },
                { Date(1, 1, 2028), 2.0, 0.95 }
            };

            Curve curve(points, referenceDate, dayCounter, convention);

            const double time = 1.5;

            const double expected =
                0.98 * std::pow(0.95 / 0.98, (time - 1.0) / (2.0 - 1.0));

            const double actual =
                Interpolation::logLinear(curve, time);

            Assert::AreEqual(expected, actual, 1e-12);
        }
    };
}