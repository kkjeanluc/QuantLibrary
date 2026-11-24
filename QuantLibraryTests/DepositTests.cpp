#include "pch.h"
#include "CppUnitTest.h"
#include "Instruments/Deposit.h"
#include "Market/Helpers/DepositRateHelper.h"
#include "Core/Date.h"
#include "Core/Calendar.h"
#include "Core/DayCounter.h"
#include "Core/BusinessDayConvention.h"
#include "Core/TARGETCalendar.h"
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
                BusinessDayConvention::ModifiedFollowing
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
                    BusinessDayConvention::ModifiedFollowing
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
                convention, BusinessDayConvention::ModifiedFollowing);

            const double expected =
                static_cast<double>(maturityDate - startDate) / 360.0;

            Assert::AreEqual(expected, deposit.yearFraction(), 1e-12);
        }
        TEST_METHOD(DiscountFactor)
        {
            using namespace Quant;
            Date referenceDate(1, 1, 2026);
            Date startDate(1, 1, 2027);
            Date maturityDate(31, 1, 2027);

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
                DayCounter::DayCountConvention::Actual360, BusinessDayConvention::ModifiedFollowing);

            std::vector<CurvePoint> points =
            {
                { Date(1, 1, 2027),1.0,0.98},
                { Date(17, 10, 2028),2.0,0.95},
                { Date(17, 10, 2029), 3.0,0.92},
                { Date(17, 10, 2031),5.0,0.90},
                { Date(17, 10, 2033),7.0,0.87},
                { Date(17, 10, 2034), 8.0,0.83},
                { Date(17, 10, 2036), 10.0,0.80},
                { Date(17, 10, 2056), 30.0,0.60},
            };

            Date refDate(1, 1, 2027);
            
            Curve curve (points, refDate, dayCounter, convention);


            DepositRateHelper helper(deposit, curve);

            const double alpha =
                static_cast<double>(maturityDate - startDate) / 360.0;

            const double expected = 1.0 / (1.0 + alpha*(0.02+0.03)/2.0 );

            Assert::AreEqual(expected, helper.discountFactor(), 1e-12);
        }


    };
}