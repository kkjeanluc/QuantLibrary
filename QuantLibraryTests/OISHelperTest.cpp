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
#include <string>

using namespace Microsoft::VisualStudio::CppUnitTestFramework;
using namespace Quant;

namespace QuantLibraryTests
{
	TEST_CLASS(OISHelperTest)
	{
	public:

		std::wstring toWString(UnitPeriod period)
		{
			switch (period)
			{
			case UnitPeriod::D: return L"D";
			case UnitPeriod::W: return L"W";
			case UnitPeriod::M: return L"M";
			case UnitPeriod::Y: return L"Y";
			default: throw std::invalid_argument("Unknown period");
			}
		};

		double converYearsinMoths(UnitPeriod freq)
		{
			switch (freq)
			{
			case UnitPeriod::Y: return 12;
			case UnitPeriod::M: return 1;
			default:
				throw std::invalid_argument("The frequency should be a month or a year");
			}
		
		};
		TEST_METHOD(OISHelper_SingleCoupon)
		{

			const Date referenceDate(19, 10, 2026);			
			Period tenor{ 1,UnitPeriod::W };
			const Date startDate(20, 10, 2026);
			const Date dateQuote(21, 10, 2026);
			const Date endDate(22, 10, 2026);
			const Period maturityPeriod{ 2,UnitPeriod::D };
			const DayCounter dayCounterCurve;
			DayCounter::DayCountConvention conventionCurve = DayCounter::DayCountConvention::Actual360;
			const DayCounter dayCounterFloating;
			DayCounter::DayCountConvention conventionFloating =DayCounter::DayCountConvention::Actual360;
			const DayCounter dayCounterFixed;
			DayCounter::DayCountConvention conventionFixed = DayCounter::DayCountConvention::Actual360;
			const DayCounter dayCounterIndex;
			DayCounter::DayCountConvention conventionIndex = DayCounter::DayCountConvention::Actual360;

			BusinessDayConvention businessDayConvention = BusinessDayConvention::ModifiedFollowing;
			std::shared_ptr<OvernightIndex> estr = std::make_shared<ESTR>(dayCounterIndex, conventionIndex);
			std::shared_ptr<Calendar> calendar = std::make_shared<TARGETCalendar>();

			OISQuote oIS{ dateQuote, startDate,endDate,0.03,0.04,tenor,estr,dayCounterFixed,dayCounterFloating,conventionFixed,conventionFloating,businessDayConvention,tenor,tenor,maturityPeriod };
			Schedule scheduleFixed{startDate,endDate,tenor,*calendar,businessDayConvention,DateGenerationRule::Forward};
			Schedule scheduleFloating{startDate,endDate,tenor,*calendar,businessDayConvention,DateGenerationRule::Forward};

			const double dfStart = 1.0;
			//const double dfEnd = 0.9990;

			std::vector<CurvePoint> points{
				CurvePoint(referenceDate, 0.0, 1.0000),
				//CurvePoint(endDate, dayCounter.yearFraction(referenceDate, endDate, convention), 0.9990)
			};
			Curve curve{ points,referenceDate, dayCounterCurve, conventionCurve };
			OISHelper oISHelper
			{
				oIS,curve,scheduleFixed,scheduleFloating

			};

			CurvePoint point = oISHelper.curvePoint();
					
			Curve calibratedCurve = curve;

			calibratedCurve.addPoint(point);

			FixedLeg fixedLeg{ scheduleFixed ,oIS.mid(),dayCounterFixed ,conventionFixed};
			OvernightLeg overnightLeg{ scheduleFloating ,dayCounterFloating ,conventionFloating,estr};

			OISSwap swap(fixedLeg, overnightLeg, 1.0, calibratedCurve);

			const double npv = swap.npv(calibratedCurve);

			Assert::IsTrue(
				std::abs(npv) < 1e-10,
				L"OISHelper: calibrated swap NPV should be close to zero."
			);

		}

		TEST_METHOD(OISHelper_ShortMaturities)
		{
			const Date referenceDate(19, 10, 2026);
			Period tenor1W{ 1,UnitPeriod::W };
			Period tenor1M{ 1,UnitPeriod::M };
			Period tenor3M{ 3,UnitPeriod::M };
			const Date startDate(20, 10, 2026);
			const Date dateQuote(21, 10, 2026);
			//const Date endDate(22, 10, 2026);
			const DayCounter dayCounterCurve;
			DayCounter::DayCountConvention conventionCurve = DayCounter::DayCountConvention::Actual360;
			const DayCounter dayCounterFloating;
			DayCounter::DayCountConvention conventionFloating = DayCounter::DayCountConvention::Actual360;
			const DayCounter dayCounterFixed;
			DayCounter::DayCountConvention conventionFixed = DayCounter::DayCountConvention::Actual360;
			const DayCounter dayCounterIndex;
			DayCounter::DayCountConvention conventionIndex = DayCounter::DayCountConvention::Actual360;
			BusinessDayConvention businessDayConvention = BusinessDayConvention::ModifiedFollowing;
			std::shared_ptr<OvernightIndex> estr = std::make_shared<ESTR>(dayCounterIndex, conventionIndex);
			std::shared_ptr<Calendar> calendar = std::make_shared<TARGETCalendar>();

			OISQuote oIS1W{ dateQuote, startDate,startDate+7,0.03,0.04,tenor1W,estr,dayCounterFixed,dayCounterFloating,conventionFixed,conventionFloating,businessDayConvention,tenor1W,tenor1W,Period{7,UnitPeriod::D} };
			OISQuote oIS1M{ dateQuote, startDate,startDate + 31,0.03,0.04,tenor1M,estr,dayCounterFixed,dayCounterFloating,conventionFixed,conventionFloating,businessDayConvention,tenor1M,tenor1M,Period{31,UnitPeriod::D} };
			OISQuote oIS3M{ dateQuote, startDate,startDate+92,0.03,0.04,tenor3M,estr,dayCounterFixed,dayCounterFloating,conventionFixed,conventionFloating,businessDayConvention,tenor3M,tenor3M,Period{92,UnitPeriod::D} };

			Schedule scheduleFixed1W{ startDate,startDate+7,tenor1W,*calendar,BusinessDayConvention::Following,DateGenerationRule::Forward };
			Schedule scheduleFloating1W{ startDate,startDate+7,tenor1W,*calendar,BusinessDayConvention::Following,DateGenerationRule::Forward };

			Schedule scheduleFixed1M{ startDate,startDate+31,tenor1M,*calendar,BusinessDayConvention::Following,DateGenerationRule::Forward };
			Schedule scheduleFloating1M{ startDate,startDate+31,tenor1M,*calendar,BusinessDayConvention::Following,DateGenerationRule::Forward };

			Schedule scheduleFixed3M{ startDate,startDate+92,tenor3M,*calendar,BusinessDayConvention::Following,DateGenerationRule::Forward };
			Schedule scheduleFloating3M{ startDate,startDate+92,tenor3M,*calendar,BusinessDayConvention::Following,DateGenerationRule::Forward };


			const double dfStart = 1.0;
			//const double dfEnd = 0.9990;

			std::vector<CurvePoint> points{
				CurvePoint(referenceDate, 0.0, 1.0000),
				//CurvePoint(endDate, dayCounter.yearFraction(referenceDate, endDate, convention), 0.9990)
			};
			Curve curve{ points,referenceDate , dayCounterCurve, conventionCurve };
			OISHelper oISHelper1W
			{
				oIS1W,curve,scheduleFixed1W,scheduleFloating1W

			};
			OISHelper oISHelper1M
			{
				oIS1M,curve,scheduleFixed1M,scheduleFloating1M

			};
			OISHelper oISHelper3M
			{
				oIS3M,curve,scheduleFixed3M,scheduleFloating3M

			};

			CurvePoint point1W = oISHelper1W.curvePoint();
			CurvePoint point1M = oISHelper1M.curvePoint();
			CurvePoint point3M = oISHelper3M.curvePoint();

			Curve calibratedCurve1W = curve;
			calibratedCurve1W.addPoint(point1W);
			FixedLeg fixedLeg1W{ scheduleFixed1W ,oIS1W.mid(),dayCounterFixed ,conventionFixed };
			OvernightLeg overnightLeg1W{ scheduleFloating1W ,dayCounterFloating ,conventionFloating,estr };

			Curve calibratedCurve1M = curve;
			calibratedCurve1M.addPoint(point1M);
			FixedLeg fixedLeg1M{ scheduleFixed1M ,oIS1M.mid(),dayCounterFixed ,conventionFixed };
			OvernightLeg overnightLeg1M{ scheduleFloating1M ,dayCounterFloating ,conventionFloating,estr };

			Curve calibratedCurve3M = curve;
			calibratedCurve3M.addPoint(point3M);
			FixedLeg fixedLeg3M{ scheduleFixed3M ,oIS3M.mid(),dayCounterFixed ,conventionFixed };
			OvernightLeg overnightLeg3M{ scheduleFloating3M ,dayCounterFloating ,conventionFloating,estr };

			OISSwap swap1W(fixedLeg1W, overnightLeg1W, 1.0, calibratedCurve1W);
			const double npv1W = swap1W.npv(calibratedCurve1W);

			OISSwap swap1M(fixedLeg1M, overnightLeg1M, 1.0, calibratedCurve1M);
			const double npv1M = swap1M.npv(calibratedCurve1M);


			OISSwap swap3M(fixedLeg3M, overnightLeg3M, 1.0, calibratedCurve3M);
			const double npv3M = swap3M.npv(calibratedCurve3M);

			Assert::IsTrue(startDate + 7 == Date(27, 10, 2026));
			Assert::IsTrue(startDate + 31 == Date(20, 11, 2026));
			Assert::IsTrue(startDate + 92 == Date(20, 1, 2027));

			Assert::IsTrue(
				std::abs(npv1W) < 1e-10,
				L"OISHelper1W: calibrated swap NPV should be close to zero."
			);

			Assert::IsTrue(
				std::abs(npv1M) < 1e-10,
				L"OISHelper1M: calibrated swap NPV should be close to zero."
			);
			Assert::IsTrue(
				std::abs(npv3M) < 1e-10,
				L"OISHelper3M: calibrated swap NPV should be close to zero."
			);
		}

		TEST_METHOD(OISHelper_LongerMaturities)
		{
			const Date referenceDate(19, 10, 2026);
			//std::vector<Period> maturities{ Period { 18,UnitPeriod::M } };//,Period { 6,UnitPeriod::M },Period { 9,UnitPeriod::M },Period {18,UnitPeriod::M },{ 2,UnitPeriod::Y } };

			std::vector<Period> maturities{ Period { 3,UnitPeriod::M },Period { 6,UnitPeriod::M },Period { 9,UnitPeriod::M },Period {18,UnitPeriod::M },{ 2,UnitPeriod::Y } };
			std::vector<Period> fixedPayments{ Period { 3,UnitPeriod::M },Period { 6,UnitPeriod::M },Period { 1,UnitPeriod::Y } };
			std::vector<Period> FloatingPayments{ Period { 1,UnitPeriod::M },Period { 3,UnitPeriod::M },Period { 6,UnitPeriod::M } };
			


			const Date startDate(20, 10, 2026);
			const Date dateQuote(21, 10, 2026);
			
			const DayCounter dayCounterCurve;
			DayCounter::DayCountConvention conventionCurve = DayCounter::DayCountConvention::Actual360;const DayCounter dayCounterFloating;
			DayCounter::DayCountConvention conventionFloating = DayCounter::DayCountConvention::Actual360;
			const DayCounter dayCounterFixed;
			DayCounter::DayCountConvention conventionFixed = DayCounter::DayCountConvention::Actual360;
			const DayCounter dayCounterIndex;
			DayCounter::DayCountConvention conventionIndex = DayCounter::DayCountConvention::Actual360;
			BusinessDayConvention businessDayConvention = BusinessDayConvention::ModifiedFollowing;
			std::shared_ptr<OvernightIndex> estr = std::make_shared<ESTR>(dayCounterIndex, conventionIndex);
			std::shared_ptr<Calendar> calendar = std::make_shared<TARGETCalendar>();

			for (Period& maturity : maturities)
			{
				const Date endDate = startDate.addPeriod(maturity);
				for (Period& fixedTenor : fixedPayments)
				{
					for (Period& floatTenor : FloatingPayments)
					{
						OISQuote oIS{dateQuote, startDate,endDate ,0.01,0.03,fixedTenor,estr,dayCounterFixed,dayCounterFloating,conventionFixed,conventionFloating,businessDayConvention,fixedTenor,floatTenor,maturity };
						Schedule scheduleFixed{ startDate,endDate,fixedTenor,*calendar,BusinessDayConvention::Following,DateGenerationRule::Forward };
						Schedule scheduleFloating{ startDate,endDate,floatTenor,*calendar,BusinessDayConvention::Following,DateGenerationRule::Forward };
						std::vector<CurvePoint> points{
							CurvePoint(referenceDate, 0.0, 1.0000),
							CurvePoint(referenceDate.addPeriod(Period{2,UnitPeriod::M}), dayCounterCurve.yearFraction(referenceDate,referenceDate.addPeriod(Period{2,UnitPeriod::M}),conventionCurve), 0.999000),
							CurvePoint(referenceDate.addPeriod(Period{4,UnitPeriod::M}), dayCounterCurve.yearFraction(referenceDate,referenceDate.addPeriod(Period{4,UnitPeriod::M}),conventionCurve), 0.94000),
							CurvePoint(referenceDate.addPeriod(Period{8,UnitPeriod::M}), dayCounterCurve.yearFraction(referenceDate,referenceDate.addPeriod(Period{8,UnitPeriod::M}),conventionCurve), 0.91000),
							CurvePoint(referenceDate.addPeriod(Period{13,UnitPeriod::M}), dayCounterCurve.yearFraction(referenceDate,referenceDate.addPeriod(Period{13,UnitPeriod::M}),conventionCurve),0.880000),
							CurvePoint(referenceDate.addPeriod(Period{3,UnitPeriod::Y}), dayCounterCurve.yearFraction(referenceDate,referenceDate.addPeriod(Period{3,UnitPeriod::Y}),conventionCurve), 0.84000),
						};
						Curve curve{ points,referenceDate , dayCounterCurve, conventionCurve};
						OISHelper oISHelper
						{
							oIS,curve,scheduleFixed,scheduleFloating

						};

						CurvePoint point = oISHelper.curvePoint();

						Curve calibratedCurve = curve;

						calibratedCurve.addPoint(point);

						FixedLeg fixedLeg{ scheduleFixed ,oIS.mid(),dayCounterFixed ,conventionFixed };
						OvernightLeg overnightLeg{ scheduleFloating ,dayCounterFloating ,conventionFloating,estr };

						OISSwap swap(fixedLeg, overnightLeg, 1.0, calibratedCurve);

						const double npv = swap.npv(calibratedCurve);


						std::wstring message =
							L"OISHelper Maturity " +
							std::to_wstring(maturity.length()) +
							L" " + toWString(maturity.periodicity()) +
							L" Fixed " +
							std::to_wstring(fixedTenor.length()) +
							L" " + toWString(fixedTenor.periodicity()) +
							L" Floating " +
							std::to_wstring(floatTenor.length()) +
							L" " + toWString(floatTenor.periodicity()) +
							L": calibrated swap NPV should be close to zero.";

						//Nombre valeur du npv du swap qui doit être null pour ce test
						Assert::IsTrue(
							std::abs(npv) < 1e-10,
							message.c_str());
						//Nombre de coupons fixes
						const size_t expectedCouponsFixed =
							std::ceil((maturity.length()* converYearsinMoths(maturity.periodicity()))/( fixedTenor.length()* converYearsinMoths(fixedTenor.periodicity())));
						Assert::AreEqual(scheduleFixed.numberOfCoupons(), expectedCouponsFixed, message.c_str());

						//Nombre de coupons flottants
						const size_t expectedCouponsFloating =
							std::ceil((maturity.length() * converYearsinMoths(maturity.periodicity())) / (floatTenor.length() * converYearsinMoths(floatTenor.periodicity())));
						Assert::AreEqual(scheduleFloating.numberOfCoupons(), expectedCouponsFloating, message.c_str());
							
					
						


					}

				};
			};
		};
			

			
		
	};
}