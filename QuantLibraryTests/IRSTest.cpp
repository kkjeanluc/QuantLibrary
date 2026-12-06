
#include "pch.h"
#include "CppUnitTest.h"
#include "Instruments/IRS.h"
#include "Market/Quotes/OISQuote.h"
#include "Market/Helpers/OISHelper.h"
#include "Curves/Curve.h"
#include "Core/Date.h"
#include "Core/DayCounter.h"
#include "Core/Schedule.h"
#include "Core/TARGETCalendar.h"
#include "Math/RootFinder.h"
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
	TEST_CLASS(IRSTest)
	{
	public:
		struct partialPoint 
		{
			std::string tenor;
			double value;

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
	
		TEST_METHOD(IRSTest_Rericing)
		{

			const Date referenceDate(30, 11, 2026);
			Period fixedTenor{ 1,UnitPeriod::Y };
			Period floatingTenor{ 3,UnitPeriod::M };
			Period maturityTenor{ 5,UnitPeriod::Y };
			const Date startDate(30, 11, 2026);
			const Date dateQuote(30, 11, 2026);
			const Date endDate= startDate.addPeriod(maturityTenor);
			const DayCounter dayCounter;
			DayCounter::DayCountConvention conventionFixed = DayCounter::DayCountConvention::Actual360;
			DayCounter::DayCountConvention conventionFloating = DayCounter::DayCountConvention::Actual360;
			DayCounter::DayCountConvention conventionCurve = DayCounter::DayCountConvention::Actual365;
			DayCounter::DayCountConvention conventionIndex = DayCounter::DayCountConvention::Actual365;
			BusinessDayConvention businessDayConvention = BusinessDayConvention::ModifiedFollowing;
			std::shared_ptr<IBORIndex> Euribor_3M = std::make_shared<Euribor3M>(dayCounter, conventionIndex);
			std::shared_ptr<Calendar> calendar = std::make_shared<TARGETCalendar>();

			//OISQuote oIS{ dateQuote, startDate,endDate,0.03,0.04,tenor,estr,dayCounter,convention,tenor,tenor };
			Schedule scheduleFixed{ startDate,endDate,fixedTenor,*calendar,businessDayConvention,DateGenerationRule::Forward };
			Schedule scheduleFloating{ startDate,endDate,floatingTenor,*calendar,businessDayConvention,DateGenerationRule::Forward };
			double rate;
			FixedLeg fixedLeg{ scheduleFixed ,0.027,dayCounter ,conventionFixed };
			FloatingLeg floatingLeg{ scheduleFloating ,dayCounter ,conventionFloating,Euribor_3M };

			//calendar->adjust(, businessDayConvention);
			std::vector<partialPoint> partialDPoints =
			{
				partialPoint{ "0Y", 1.0000 },
				partialPoint{"1Y", 0.980199 },
				partialPoint{ "2Y", 0.95887 },
				partialPoint{ "3Y", 0.936003 },
				partialPoint{ "4Y", 0.912005 },
				partialPoint{ "5Y", 0.88692 },
				partialPoint{ "7Y", 0.839457 },
				partialPoint{ "10Y", 0.771052 }
			};
			std::vector<CurvePoint> discountPoints;
			
		for (auto& partialDPoint: partialDPoints)
		{
			Date adjRefDate = calendar->adjust(referenceDate, businessDayConvention);
			Date adjMaturityDate = calendar->adjust(referenceDate.addPeriod(StringTenorToPeriod(partialDPoint.tenor)), businessDayConvention);
			CurvePoint p{ CurvePoint(adjMaturityDate,dayCounter.yearFraction(adjRefDate,adjMaturityDate,conventionCurve), partialDPoint.value) };
			discountPoints.push_back(p);		

		}

		Curve discountCurve{ discountPoints,referenceDate , dayCounter, conventionCurve };

		std::vector<partialPoint> partialFPoints =
		{
			partialPoint{"0Y",1},
			partialPoint{"1Y",0.97824},
			partialPoint{"2Y",0.9541},
			partialPoint{"3Y",0.927743},
			partialPoint{"4Y",0.901226},
			partialPoint{"5Y",0.873716},
			partialPoint{"7Y",0.821894},
			partialPoint{"10Y",0.748264}
		};

		std::vector<CurvePoint> forwardPoints;

		for (auto& partialFPoint : partialFPoints)
		{

			Date adjRefDate = calendar->adjust(referenceDate, businessDayConvention);
			Date adjMaturityDate = calendar->adjust(referenceDate.addPeriod(StringTenorToPeriod(partialFPoint.tenor)), businessDayConvention);
			CurvePoint p{ CurvePoint(adjMaturityDate,dayCounter.yearFraction(adjRefDate,adjMaturityDate,conventionCurve), partialFPoint.value) };
			forwardPoints.push_back(p);


		}
			
			Curve forwardCurve{ forwardPoints,referenceDate , dayCounter, conventionCurve };

			IRS IRS{ fixedLeg,floatingLeg ,10000000.0,forwardCurve,discountCurve };
			


			const double fixedNPV = IRS.fixedLegNPV();
			const double floatingNPV = IRS.floatingLegNPV();
			const double npv = IRS.npv();


			Assert::AreEqual(1278876.6375, fixedNPV, 1e-10,
				L"le fixedNPV de IRS repricing est incorrect ");

			Assert::AreEqual(1272699.2617615457, floatingNPV, 1e-10,
			L"le floatingNPV de IRS repricing est incorrect");

			Assert::AreEqual(6177.3757384542841, npv, 1e-10,
			L"IRS repricing est incorrect");
			
		}

		TEST_METHOD(IRSParRateTest)
		{

			const Date referenceDate(30, 11, 2026);
			Period fixedTenor{ 1,UnitPeriod::Y };
			Period floatingTenor{ 3,UnitPeriod::M };
			Period maturityTenor{ 5,UnitPeriod::Y };
			const Date startDate(30, 11, 2026);
			const Date dateQuote(30, 11, 2026);
			const Date endDate = startDate.addPeriod(maturityTenor);
			const DayCounter dayCounter;
			DayCounter::DayCountConvention conventionFixed = DayCounter::DayCountConvention::Actual360;
			DayCounter::DayCountConvention conventionFloating = DayCounter::DayCountConvention::Actual360;
			DayCounter::DayCountConvention conventionCurve = DayCounter::DayCountConvention::Actual365;
			DayCounter::DayCountConvention conventionIndex = DayCounter::DayCountConvention::Actual365;
			BusinessDayConvention businessDayConvention = BusinessDayConvention::ModifiedFollowing;
			std::shared_ptr<IBORIndex> Euribor_3M = std::make_shared<Euribor3M>(dayCounter, conventionIndex);
			std::shared_ptr<Calendar> calendar = std::make_shared<TARGETCalendar>();

			//OISQuote oIS{ dateQuote, startDate,endDate,0.03,0.04,tenor,estr,dayCounter,convention,tenor,tenor };
			Schedule scheduleFixed{ startDate,endDate,fixedTenor,*calendar,businessDayConvention,DateGenerationRule::Forward };
			Schedule scheduleFloating{ startDate,endDate,floatingTenor,*calendar,businessDayConvention,DateGenerationRule::Forward };
			double rate;
			FixedLeg fixedLeg{ scheduleFixed ,0.027,dayCounter ,conventionFixed };
			FloatingLeg floatingLeg{ scheduleFloating ,dayCounter ,conventionFloating,Euribor_3M };

			//calendar->adjust(, businessDayConvention);
			std::vector<partialPoint> partialDPoints =
			{
				partialPoint{ "0Y", 1.0000 },
				partialPoint{"1Y", 0.980199 },
				partialPoint{ "2Y", 0.95887 },
				partialPoint{ "3Y", 0.936003 },
				partialPoint{ "4Y", 0.912005 },
				partialPoint{ "5Y", 0.88692 },
				partialPoint{ "7Y", 0.839457 },
				partialPoint{ "10Y", 0.771052 }
			};
			std::vector<CurvePoint> discountPoints;

			for (auto& partialDPoint : partialDPoints)
			{
				Date adjRefDate = calendar->adjust(referenceDate, businessDayConvention);
				Date adjMaturityDate = calendar->adjust(referenceDate.addPeriod(StringTenorToPeriod(partialDPoint.tenor)), businessDayConvention);
				CurvePoint p{ CurvePoint(adjMaturityDate,dayCounter.yearFraction(adjRefDate,adjMaturityDate,conventionCurve), partialDPoint.value) };
				discountPoints.push_back(p);

			}

			Curve discountCurve{ discountPoints,referenceDate , dayCounter, conventionCurve };

			std::vector<partialPoint> partialFPoints =
			{
				partialPoint{"0Y",1},
				partialPoint{"1Y",0.97824},
				partialPoint{"2Y",0.9541},
				partialPoint{"3Y",0.927743},
				partialPoint{"4Y",0.901226},
				partialPoint{"5Y",0.873716},
				partialPoint{"7Y",0.821894},
				partialPoint{"10Y",0.748264}
			};

			std::vector<CurvePoint> forwardPoints;

			for (auto& partialFPoint : partialFPoints)
			{

				Date adjRefDate = calendar->adjust(referenceDate, businessDayConvention);
				Date adjMaturityDate = calendar->adjust(referenceDate.addPeriod(StringTenorToPeriod(partialFPoint.tenor)), businessDayConvention);
				CurvePoint p{ CurvePoint(adjMaturityDate,dayCounter.yearFraction(adjRefDate,adjMaturityDate,conventionCurve), partialFPoint.value) };
				forwardPoints.push_back(p);


			}

			Curve forwardCurve{ forwardPoints,referenceDate , dayCounter, conventionCurve };


			auto function = [&](double rate)
			{
				IRS IRS(FixedLeg{ scheduleFixed ,rate,dayCounter ,conventionFixed }, floatingLeg, 10000000.0, forwardCurve, discountCurve);
				return IRS.npv();
			};
			double root = RootFinder::bisectionFunction(function,0.01,0.1,1.e-12,1000);
		
			IRS IRS{ FixedLeg { scheduleFixed ,root,dayCounter ,conventionFixed },floatingLeg ,10000000.0,forwardCurve,discountCurve };

			const double npv = IRS.npv();


			Assert::AreEqual(0.026869581521745275, root, 1e-10,
				L" Le taux n'est pas le bon attendu");

			Assert::AreEqual(0, npv, 1e-5,
				L" IRS ne reprice pas à zero");

		}
	};
}