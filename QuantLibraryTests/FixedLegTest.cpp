#include "pch.h"
#include "CppUnitTest.h"
#include "Instruments/Deposit.h"
#include "Market/Helpers/DepositRateHelper.h"
#include "InterestRateIndexes/InterestRateIndex.h"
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
    TEST_CLASS(FixedLegTest)
    {
    public:

        TEST_METHOD(FixedLegTestgeneratingFixedCoupons)
        {

            Date startDate(15, 1, 2026);
            Date maturityDate(28, 02, 2027);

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
            //std::shared_ptr<const OvernightIndex> Index = std::make_shared<ESTR>(dayCounter, convention);

            FixedLeg fixedLeg(
                schedule,
                0.02,// Contractual swap rate
                dayCounter,
                DayCounter::DayCountConvention::Actual360);
            // number of coupon
            const auto coupons = fixedLeg.coupons(100.0);
            Assert::AreEqual<std::size_t>(
                5,
                coupons.size()
            );
            // check the amount of coupon
            int j=0;
            for (const auto &i : coupons)
            {
                
                Assert::AreEqual(
                   100.0*0.02*(schedule.adjustedDates()[j + 1] - schedule.adjustedDates()[j])/360.0,
                    i.couponAmount,10e-10,
                    (L"The coupon " + std::to_wstring(j) + L" is not ok").c_str() );
                j += 1;
            }

            for (std::size_t j = 0; j < coupons.size(); ++j)
            {
                Assert::IsTrue(
                    coupons[j].paymentDate == schedule.adjustedDates()[j + 1]
                );
            }
           
        }
    };
}