#include "pch.h"
#include "CppUnitTest.h"
#include "Instruments/Deposit.h"
#include "Instruments/DepositRateHelper.h"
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

            Date startDate(15, 10, 2026);
            Date maturityDate(15, 1, 2027);

            DayCounter dayCounter;

            // À adapter si TARGETCalendar est défini dans ton projet.
            std::shared_ptr<const Calendar> calendar;

            // Le calendrier doit être non nul avec les contrôles proposés.
            // Remplacer TARGETCalendar par le nom exact de ta classe concrète.
            calendar = std::make_shared<TARGETCalendar>();

            Deposit deposit(
                startDate,
                maturityDate,
                1000000.0,
                "Deposit EUR 3M",
                0.032,
                dayCounter,
                calendar,
                2,
                BusinessDayConvention::ModifiedFollowing, DayCounter::DayCountConvention::Actual360
            );


            Assert::AreEqual(
                1000000.0,
                deposit.nominal(),
                1e-10
            );
            auto u = 1.0;


            Assert::AreEqual(
                0.032,
                deposit.marketRate(),
                1e-12
            );

            Assert::AreEqual(
                std::string("Deposit EUR 3M"),
                deposit.name()
            );

            Assert::AreEqual(
                std::string("Deposit"),
                deposit.type()
            );

            Assert::AreEqual(
                2,
                deposit.fixingDays()
            );

            Assert::IsTrue(
                deposit.startDate() == startDate
            );

            Assert::IsTrue(
                deposit.maturityDate() == maturityDate
            );

            Assert::IsTrue(
                deposit.calendar() != nullptr
            );
        }
    
        TEST_METHOD(InstrumentPolymorphism)
        {
            using namespace Quant;

            Date startDate(15, 10, 2026);
            Date maturityDate(15, 1, 2027);
            DayCounter dayCounter;

            std::shared_ptr<const Calendar> calendar =
                std::make_shared<TARGETCalendar>();

            std::unique_ptr<Instrument> instrument(
                new Deposit(
                    startDate,
                    maturityDate,
                    1000000.0,
                    "Deposit EUR 3M",
                    0.032,
                    dayCounter,
                    calendar,
                    2,
                    BusinessDayConvention::ModifiedFollowing, DayCounter::DayCountConvention::Actual360
                )

            );
            Assert::AreEqual(
                std::string("Deposit"),
                instrument->type()
            );

        }
        TEST_METHOD(ConstructorRejectsNullCalendar)
        {
            using namespace Quant;

            Date startDate(15, 10, 2026);
            Date maturityDate(15, 1, 2027);
            DayCounter dayCounter;

            std::shared_ptr<const Calendar> calendar;

            Assert::ExpectException<std::invalid_argument>(
                [&]()
                {
                    Deposit deposit(
                        startDate,
                        maturityDate,
                        1000000.0,
                        "Deposit EUR 3M",
                        0.032,
                        dayCounter,
                        calendar,
                        2,
                        BusinessDayConvention::ModifiedFollowing, DayCounter::DayCountConvention::Actual360
                    );
                }
            );
        }
        TEST_METHOD(YearFractionActual360)
        {
            using namespace Quant;

            Date startDate(1, 1, 2026);
            Date maturityDate(31, 1, 2026);

            DayCounter dayCounter;
            std::shared_ptr<const Calendar> calendar =
                std::make_shared<TARGETCalendar>();

            Deposit deposit(
                startDate,
                maturityDate,
                1000000.0,
                "Deposit EUR 1M",
                0.02,
                dayCounter,
                calendar,
                2,
                BusinessDayConvention::ModifiedFollowing,
                DayCounter::DayCountConvention::Actual360);

            const double expected =
                static_cast<double>(maturityDate - startDate) / 360.0;

            Assert::AreEqual(expected, deposit.yearFraction(), 1e-12);
        }
        TEST_METHOD(DiscountFactor)
        {
            using namespace Quant;

            Date startDate(1, 1, 2026);
            Date maturityDate(31, 1, 2026);

            DayCounter dayCounter;

            std::shared_ptr<const Calendar> calendar =
                std::make_shared<TARGETCalendar>();

            Deposit deposit(
                startDate,
                maturityDate,
                1000000.0,
                "Deposit EUR 1M",
                0.02,
                dayCounter,
                calendar,
                2,
                BusinessDayConvention::ModifiedFollowing,
                DayCounter::DayCountConvention::Actual360);

            std::vector<CurvePoint> points =
            {
                { Date(17, 10, 2027),1.0,0.98},
                { Date(17, 10, 2028),2.0,0.95},
                { Date(17, 10, 2029), 3.0,0.92},
                { Date(17, 10, 2031),5.0,0.90},
                { Date(17, 10, 2033),7.0,0.87},
                { Date(17, 10, 2034), 8.0,0.83},
                { Date(17, 10, 2036), 10.0,0.80},
                { Date(17, 10, 2056), 30.0,0.60},
            };

            Date refDate(17, 10, 2026);
            
            Curve curve(points, refDate);


            DepositRateHelper helper(deposit, curve);

            const double alpha =
                static_cast<double>(maturityDate - startDate) / 360.0;

            const double expected = 1.0 / (1.0 + 0.02 * alpha);

            Assert::AreEqual(expected, helper.discountFactor(), 1e-12);
        }


    };
}