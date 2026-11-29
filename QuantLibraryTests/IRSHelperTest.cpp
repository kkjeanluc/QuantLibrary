#include "pch.h"
#include "CppUnitTest.h"
#include "Instruments/IRS.h"
#include "Market/Quotes/IRSQuote.h"
#include "Market/Helpers/IRSHelper.h"
#include "Curves/Curve.h"
#include "Core/Date.h"
#include "Core/DayCounter.h"
#include "Core/Schedule.h"
#include "Core/TARGETCalendar.h"
#include "InterestRateIndexes/Euribor3M.h"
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
	TEST_CLASS(IRSHelperTest)
	{
	public:
		struct partialPoint
		{
			std::string tenor;
			double value;

		};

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
			}
		};

		Period StringTenorToPeriod(const std::string& tenor) const
		{


			if (tenor.size() < 2)
				throw std::invalid_argument("Invalid tenor: " + tenor);

			int value = std::stoi(tenor.substr(0, tenor.size() - 1));

			switch (tenor.back())
			{
			case 'W': return Period{ value, UnitPeriod::W };
			case 'M': return Period{ value, UnitPeriod::M };
			case 'Y': return Period{ value, UnitPeriod::Y };
			default:
				throw std::invalid_argument("Invalid tenor: " + tenor);
			}
		};


		TEST_METHOD(OISHelperLongerShortMaturities)
		{
			const Date referenceDate(19, 10, 2026);
			const Date startDate(20, 10, 2026);
			const Date dateQuote(21, 10, 2026);

			DayCounter::DayCountConvention conventionDiscountCurve = DayCounter::DayCountConvention::Actual365;
			DayCounter::DayCountConvention conventionForwardCurve = DayCounter::DayCountConvention::Actual365;
			const DayCounter dayCounterFloating;
			DayCounter::DayCountConvention conventionFloating = DayCounter::DayCountConvention::Actual360;
			const DayCounter dayCounterFixed;
			DayCounter::DayCountConvention conventionFixed = DayCounter::DayCountConvention::Actual360;
			const DayCounter dayCounterIndex;
			DayCounter::DayCountConvention conventionIndex = DayCounter::DayCountConvention::Actual360;
			std::shared_ptr<const IBORIndex> Ebor3M = std::make_shared<const Euribor3M>(dayCounterIndex, conventionIndex);
			std::shared_ptr<Calendar> calendar = std::make_shared<TARGETCalendar>();
			BusinessDayConvention businessDayConvention = BusinessDayConvention::ModifiedFollowing;
			const DayCounter dayCounterDiscountCurve;
			const DayCounter dayCounterForwardCurve;
	

			//std::vector<Period> maturities{ Period { 18,UnitPeriod::M },Period { 2,UnitPeriod::Y },Period { 4,UnitPeriod::Y } };//,Period { 6,UnitPeriod::M },Period { 9,UnitPeriod::M },Period {18,UnitPeriod::M },{ 2,UnitPeriod::Y } };

			std::vector<Period> maturities{ Period { 1,UnitPeriod::M },Period { 6,UnitPeriod::M },Period { 18,UnitPeriod::M },Period {3,UnitPeriod::Y },{ 5,UnitPeriod::Y } };
			std::vector<Period> fixedAccruals{ Period { 3,UnitPeriod::M },Period { 6,UnitPeriod::M },Period { 1,UnitPeriod::Y } };
			std::vector<Period> FloatingAccruals{ Period { 1,UnitPeriod::M },Period { 3,UnitPeriod::M },Period { 6,UnitPeriod::M } };
			std::vector<Period> fixedPayments{ Period { 3,UnitPeriod::M },Period { 6,UnitPeriod::M },Period { 1,UnitPeriod::Y } };
			std::vector<Period> FloatingPayments{ Period { 1,UnitPeriod::M },Period { 3,UnitPeriod::M },Period { 6,UnitPeriod::M } };

			//Loading de la courbe de discount 
			std::vector<partialPoint> partialDPoints =
			{
				partialPoint{"0M",1},
				partialPoint{"1M",0.99848037},
				partialPoint{"3M",0.9952267},
				partialPoint{"6M",0.99010435},
				partialPoint{"9M",0.98464216},
				partialPoint{"1Y",0.97921896},
				partialPoint{"18M",0.968113},
				partialPoint{"2Y",0.95695112},
				partialPoint{"3Y",0.93349},
				partialPoint{"4Y",0.908523},
				partialPoint{"5Y",0.882466},


			};
			std::vector<CurvePoint> discountPoints;

			for (auto& partialDPoint : partialDPoints)
			{
				Date adjRefDate = calendar->adjust(referenceDate, businessDayConvention);
				Date adjMaturityDate = calendar->adjust(referenceDate.addPeriod(StringTenorToPeriod(partialDPoint.tenor)), businessDayConvention);
				CurvePoint p{ CurvePoint(adjMaturityDate,dayCounterDiscountCurve.yearFraction(adjRefDate,adjMaturityDate,conventionDiscountCurve), partialDPoint.value) };
				discountPoints.push_back(p);

			}

			Curve discountCurve{ discountPoints,referenceDate , dayCounterDiscountCurve, conventionDiscountCurve };

			//Loading de la courbe de Courbe forward EURIBOR 3M à enrichir avec les nouvelles cotes 
			std::vector<partialPoint> partialFPoints =
			{
				partialPoint{"0M",1},
				partialPoint{"2M",0.9967},
				partialPoint{"3M",0.995},
				partialPoint{"6M",0.99},
				//partialPoint{"9M",0.9848},
				partialPoint{"1Y",0.9785},
				//partialPoint{"18M",0.965},
				//partialPoint{"2Y",0.95},
				partialPoint{"3Y",0.92},
				//partialPoint{"5Y",0.86},
			
			};
			std::vector<CurvePoint> ForwardPoints;

			for (auto& partialFPoint : partialFPoints)
			{
				Date adjRefDate = calendar->adjust(referenceDate, businessDayConvention);
				Date adjMaturityDate = calendar->adjust(referenceDate.addPeriod(StringTenorToPeriod(partialFPoint.tenor)), businessDayConvention);
				CurvePoint p{ CurvePoint(adjMaturityDate,dayCounterForwardCurve.yearFraction(adjRefDate,adjMaturityDate,conventionForwardCurve), partialFPoint.value) };
				ForwardPoints.push_back(p);

			}
			Curve forwardCurve{ ForwardPoints,referenceDate , dayCounterForwardCurve, conventionForwardCurve };

			
	


			for (Period& maturity : maturities)			{
				const Date endDate = startDate.addPeriod(maturity);
				for (Period& fixedAccrualTenor : fixedAccruals)
				{
					for (Period& floatingAccrualTenor : FloatingAccruals)
					{
						for (Period& fixedPayment : fixedPayments)
						{
							for (Period& floatPayment : FloatingPayments)
							{

								IRSQuote iRS{dateQuote, startDate,endDate ,0.01,0.03,fixedAccrualTenor,floatingAccrualTenor,
									Ebor3M,dayCounterFixed,dayCounterFloating,conventionFixed,conventionFloating,
									businessDayConvention,fixedPayment,floatPayment };
								Schedule scheduleFixed{ startDate,endDate,fixedAccrualTenor,*calendar,businessDayConvention,DateGenerationRule::Forward };
								Schedule scheduleFloating{ startDate,endDate,floatingAccrualTenor,*calendar,businessDayConvention,DateGenerationRule::Forward };

								IRSHelper iRSHelper
								{
									iRS,forwardCurve,discountCurve,scheduleFixed,scheduleFloating

								};

								CurvePoint point = iRSHelper.curvePoint();

								Curve calibratedCurve = forwardCurve;

								calibratedCurve.addPoint(point);

								FixedLeg fixedLeg{ scheduleFixed ,iRS.mid(),dayCounterFixed ,conventionFixed };
								FloatingLeg floatingLeg{ scheduleFloating,dayCounterFloating ,conventionFloating,Ebor3M };

								IRS swap(fixedLeg, floatingLeg, 1.0, calibratedCurve,discountCurve);

								const double npv = swap.npv(calibratedCurve);


								std::wstring message =
									L"OISHelper Maturity" +
									std::to_wstring(maturity.length()) +
									L"" + toWString(maturity.periodicity()) +
									L" Fixed" +
									std::to_wstring(fixedAccrualTenor.length()) +
									L"" + toWString(fixedAccrualTenor.periodicity()) +
									L" Floating" +
									std::to_wstring(floatingAccrualTenor.length()) +
									L"" + toWString(floatingAccrualTenor.periodicity()) +
									L" Fixed payment";
									/*std::to_wstring(fixedPayment.length()) +
									L"" + toWString(fixedPayment.periodicity()) +
									L" Floating payment" +
									std::to_wstring(floatPayment.length()) +
									L"" + toWString(floatPayment.periodicity()) +								

									L": calibrated swap NPV should be close to zero.";*/

								//Nombre valeur du npv du swap qui doit être null pour ce test
								Assert::IsTrue(
									std::abs(npv) < 1e-10,
									message.c_str());
								//Nombre de coupons fixes
								const size_t expectedCouponsFixed =
									std::ceil((maturity.length() * converYearsinMoths(maturity.periodicity())) / (fixedAccrualTenor.length() * converYearsinMoths(fixedAccrualTenor.periodicity())));
								Assert::AreEqual(scheduleFixed.numberOfCoupons(), expectedCouponsFixed, message.c_str());

								//Nombre de coupons flottants
								const size_t expectedCouponsFloating =
									std::ceil((maturity.length() * converYearsinMoths(maturity.periodicity())) / (floatingAccrualTenor.length() * converYearsinMoths(floatingAccrualTenor.periodicity())));
								Assert::AreEqual(scheduleFloating.numberOfCoupons(), expectedCouponsFloating, message.c_str());


							}
						}


					}

				};
			};
		};
	};
}