
#include "pch.h"
#include "CppUnitTest.h"
#include "Instruments/OISSwap.h"
#include "Market/Quotes/OISQuote.h"
#include "Market/Helpers/OISHelper.h"
#include "Math/RootFinder.h"
#include "Curves/Curve.h"
#include "Core/Date.h"
#include "Core/DayCounter.h"
#include "Core/Schedule.h"
#include "Core/TARGETCalendar.h"
#include <cmath>
#include <memory>
#include <vector>

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

namespace QuantLibraryTests
{
    using namespace Quant;

    TEST_CLASS(RootFinderTest)
    {
    public:
        TEST_METHOD(FindaRoot_WhenGiventa_Function)
        {
            using namespace Quant;

            auto function = [&](double x) {
                return x * x - 2.0;
                };
           double root= RootFinder::bisectionParam(function, -1.0, 2.0);
           Assert::AreEqual(std::sqrt(2.0), root, 1e-10);
        }
    };
}