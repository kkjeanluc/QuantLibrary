#include "pch.h"
#include "CppUnitTest.h"
#include "Instruments/Deposit.h"
#include "Market/Helpers/DepositRateHelper.h"
#include "InterestRateIndexes/InterestRateIndex.h"
#include "InterestRateIndexes/OvernightIndex.h"
#include "Curves/OISBootstrapper.h"
#include "Curves/Interpolation.h"
#include "Market/Quotes/OISQuote.h"
#include "Market/Helpers/OISHelper.h"
#include "InterestRateIndexes/ESTR.h"
#include "Instruments/OvernightLeg.h"
#include "Utilities/CsvReader.h"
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
#include <fstream>
#include <iostream>
#include <sstream>
#include <cmath>
#include <vector>
using namespace Microsoft::VisualStudio::CppUnitTestFramework;
using namespace Quant;
namespace QuantLibraryTests
{
    TEST_CLASS(OISBootstrapperTest)
    {
    public:

        Period StringTenorToPeriod(const CsvReader::OISMarketData& oIS) const
        {
            const std::string& t = oIS.tenor;

            if (t.size() < 2)
                throw std::invalid_argument("Invalid tenor: " + t);

            int value = std::stoi(t.substr(0, t.size() - 1));

            switch (t.back())
            {
            case 'W': return Period{ value, UnitPeriod::W };
            case 'M': return Period{ value, UnitPeriod::M };
            case 'Y': return Period{ value, UnitPeriod::Y };
            default:
                throw std::invalid_argument("Invalid tenor: " + t);
            }
        };
        struct Errors
        {
            std::string tenor;
            double err;

        };
        TEST_METHOD(OISBootstrapperCurveConstruction)
        {
            //Paramètres standard utilisés
           // DayCounter dayCounter;
           // DayCounter::DayCountConvention convention = DayCounter::DayCountConvention::Actual360;
            BusinessDayConvention businessDayConvention = BusinessDayConvention::Following;


            const DayCounter dayCounterCurve;
            DayCounter::DayCountConvention conventionCurve = DayCounter::DayCountConvention::Actual360;
            const DayCounter dayCounterFloating;
            DayCounter::DayCountConvention conventionFloating = DayCounter::DayCountConvention::Actual360;
            const DayCounter dayCounterFixed;
            DayCounter::DayCountConvention conventionFixed = DayCounter::DayCountConvention::Actual360;
            const DayCounter dayCounterIndex;
            DayCounter::DayCountConvention conventionIndex = DayCounter::DayCountConvention::Actual360;

            Date referenceDate(25, 11, 2026);
            Date QuoteDate(25, 11, 2026);
            TARGETCalendar calendar;
            Date startDate = calendar.adjust(QuoteDate, businessDayConvention);  //     startDate= Spot(J+2)          
            
            std::shared_ptr<const OvernightIndex> index = std::make_shared<ESTR>(dayCounterIndex, conventionIndex);

            std::string path = "C:/Users/kkjea/source/repos/QuantLibrary/Data/Market/EUR_ESTR_OIS_Market_Quotes.csv";
            std::vector<CsvReader::OISMarketData> oISDatas = CsvReader::readOIS(path);
            std::vector<std::shared_ptr<const MarketQuote>> OISQuotes;
            for (auto& ois: oISDatas)
            {

                Period tenor = StringTenorToPeriod(ois);
                Period annually{ 1,UnitPeriod::Y };// Fréquence de paiement et de capitalisation des intérets sont ici identiques et annuels
                Date maturityDate = calendar.adjust(QuoteDate.addPeriod(tenor), businessDayConvention);
                Schedule schedule(
                    startDate,
                    maturityDate,
                    annually,
                    calendar,
                    businessDayConvention,
                    DateGenerationRule::Forward,
                    false);
                auto oisQuote = std::make_shared<OISQuote>(QuoteDate, startDate, maturityDate, ois.bid, ois.ask, annually, index, dayCounterFixed, dayCounterFloating, conventionFixed, conventionFloating, businessDayConvention, annually, annually, tenor);
                OISQuotes.push_back(oisQuote);
            };

            OISBootstrapper oISBootstrapper{ OISQuotes,referenceDate,dayCounterCurve,conventionCurve };
           Curve curve=oISBootstrapper.curveBuilder();
           std::vector<Errors> errorsNPV;
           for (auto& ois : oISDatas)
           {

               Period tenor = StringTenorToPeriod(ois);
               Period annually{ 1,UnitPeriod::Y };
               Date maturityDate = calendar.adjust(QuoteDate.addPeriod(tenor), businessDayConvention);
               Schedule schedule(
                   startDate,
                   maturityDate,
                   annually,
                   calendar,
                   businessDayConvention,
                   DateGenerationRule::Forward,
                   false);
               FixedLeg fixedleg{ schedule,(ois.ask+ois.bid)/2.0,dayCounterFixed,conventionFixed};
               OvernightLeg overnightLeg{ schedule,dayCounterFloating,conventionFloating,index};
               OISSwap oISSwap{ fixedleg ,overnightLeg,1,curve };
               Errors e{ ois.tenor,oISSwap.npv() };
               errorsNPV.push_back(e);
              Assert::AreEqual(0.0, oISSwap.npv(), 1.e-05,(L"Swap tenor " + std::wstring(ois.tenor.begin(), ois.tenor.end())+L"n'est pas zero").c_str());

           }

        }
            
        
        
        
    };
}