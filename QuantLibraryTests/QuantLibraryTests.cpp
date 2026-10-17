#include "pch.h"
#include "CppUnitTest.h"
#include "Core/TARGETCalendar.h"
#include "Core/Schedule.h"
#include "Core/DayCounter.h"

using namespace Microsoft::VisualStudio::CppUnitTestFramework;
using namespace Quant;

namespace QuantLibraryTests
{
    TEST_CLASS(ScheduleTests)
    {
    public:

        TEST_METHOD(Actual360CalculatesYearFraction)
        {
            DayCounter counter;

            Date startDate(1, 1, 2026);
            Date endDate(1, 4, 2026);

            Assert::AreEqual(
                90.0 / 360.0,
                counter.actual360(startDate, endDate),
                1e-12);
        }

        TEST_METHOD(Actual365CalculatesYearFraction)
        {
            DayCounter counter;

            Date startDate(1, 1, 2026);
            Date endDate(1, 4, 2026);

            Assert::AreEqual(
                90.0 / 365.0,
                counter.actual365(startDate, endDate),
                1e-12);
        }

    };
}


