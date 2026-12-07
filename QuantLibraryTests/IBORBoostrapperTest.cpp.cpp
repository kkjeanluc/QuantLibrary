#include "pch.h"
#include "CppUnitTest.h"
#include "Instruments/Deposit.h"
#include "Market/Helpers/DepositRateHelper.h"
#include "InterestRateIndexes/InterestRateIndex.h"
#include "InterestRateIndexes/IBORIndex.h"
#include "Curves/IBORBoostrapper.h"
#include "Curves/OISBootstrapper.h"
#include "Curves/Interpolation.h"
#include "Market/Quotes/IRSQuote.h"
#include "Market/Quotes/FRAQuote.h"
#include "Market/Quotes/DepositQuote.h"
#include "Market/Helpers/FRAHelper.h"
#include "Market/Helpers/IRSHelper.h"
#include "InterestRateIndexes/ESTR.h"
#include "InterestRateIndexes/Euribor3M.h"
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
    TEST_CLASS(IBORBootstrapperTest)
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

        Period StringTenorToPeriod(const  std::string& t) const
        {
            //const std::string& t = iBORdata.maturityTenor;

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
        Curve DiscountCurveCalibration()
        {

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
            Date startDate = calendar.adjust(QuoteDate + 2, businessDayConvention);  //     startDate= Spot(J+2)          

            std::shared_ptr<const OvernightIndex> index = std::make_shared<ESTR>(dayCounterIndex, conventionIndex);

            std::string path = "C:/Users/kkjea/source/repos/QuantLibrary/Data/Market/EUR_ESTR_OIS_Market_Quotes.csv";
            std::vector<CsvReader::OISMarketData> oISDatas = CsvReader::readOIS(path);
            std::vector<std::shared_ptr<const MarketQuote>> OISQuotes;
            for (auto& ois : oISDatas)
            {

                Period tenor = StringTenorToPeriod(ois);
                Period annually{ 1,UnitPeriod::Y };
                Date maturityDate = startDate.addPeriod(tenor);
                Schedule schedule(
                    startDate,
                    maturityDate,
                    tenor,
                    calendar,
                    businessDayConvention,
                    DateGenerationRule::Forward,
                    false);
                auto oisQuote = std::make_shared<OISQuote>(QuoteDate, startDate, maturityDate, ois.bid, ois.ask, tenor, index, dayCounterFixed, dayCounterFloating, conventionFixed, conventionFloating, businessDayConvention, annually, annually,tenor);
                OISQuotes.push_back(oisQuote);
            };

            OISBootstrapper oISBootstrapper{ OISQuotes,referenceDate,dayCounterCurve,conventionCurve };
            return oISBootstrapper.curveBuilder();
        }

        Curve ForwardCurveCalibration() 
        {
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
            Date quoteDate(25, 11, 2026);
            TARGETCalendar calendar;
            // Date startDate = calendar.adjust(QuoteDate + 2, businessDayConvention);  //     startDate= Spot(J+2)          

            std::shared_ptr<const IBORIndex> index = std::make_shared<Euribor3M>(dayCounterIndex, conventionIndex);

            std::string path = "C:/Users/kkjea/source/repos/QuantLibrary/Data/Market/IBORBootstrapper_MarketQuotes.csv";
            std::vector<CsvReader::IBORMarketData> iBORDatas = CsvReader::readIBOR(path);
            std::vector<std::shared_ptr<const MarketQuote>> iBORQuotes;
            for (std::size_t i = 0; i < iBORDatas.size(); ++i)
            {
                const auto& ibor = iBORDatas[i];
                Period maturityTenor = StringTenorToPeriod(ibor.maturityTenor);

                switch (ibor.typeQuote)
                {
                case QuoteType::Deposit:
                {
                    const Date startDate = (i == 0)
                        ? referenceDate
                        : calendar.adjust(quoteDate + 2, businessDayConvention);

                    Date maturityDate = startDate.addPeriod(maturityTenor);
                    auto quote = std::make_shared<DepositQuote>(quoteDate, startDate, maturityDate, ibor.bid, ibor.ask, "EURIBOR 3M", dayCounterFixed, conventionFixed, businessDayConvention,maturityTenor);
                    if (!quote)
                    {
                        throw std::invalid_argument(" Quote not valide");

                    }
                    iBORQuotes.push_back(quote);
                    break;
                }
                case QuoteType::FRA:
                {
                    Date quoteDateAdj = calendar.adjust(quoteDate + 2, businessDayConvention);
                    Period startTenor = StringTenorToPeriod(ibor.startTenor);
                    Date startDate = quoteDateAdj.addPeriod(startTenor); //     startDate= Spot(J+2) 
                    Date maturityDate = quoteDateAdj.addPeriod(maturityTenor);
                    auto quote = std::make_shared<FRAQuote>(quoteDate, startDate, maturityDate, ibor.bid, ibor.ask, "EURIBOR 3M", dayCounterFixed, conventionFixed, businessDayConvention, startTenor,maturityTenor);
                    if (!quote)
                    {
                        throw std::invalid_argument(" Quote not valide");

                    }
                    iBORQuotes.push_back(quote);
                    break;
                }
                case QuoteType::Swap:
                {
                    // Period maturityDate = StringTenorToPeriod(ibor.maturityTenor);
                    Period fixedAccrualTenor = StringTenorToPeriod(ibor.fixedFrequency);
                    Period floatingAccrualTenor = StringTenorToPeriod(ibor.floatingFrequency);
                    Date startDate = calendar.adjust(quoteDate + 2, businessDayConvention); //     startDate= Spot(J+2) 
                    Date maturityDate = startDate.addPeriod(maturityTenor);
                    Schedule scheduleFixed(
                        startDate,
                        maturityDate,
                        fixedAccrualTenor,// StringTenorToPeriod(ibor.fixedFrequency),
                        calendar,
                        businessDayConvention,
                        DateGenerationRule::Forward,
                        false);
                    Schedule scheduleFloating(
                        startDate,
                        maturityDate,
                        floatingAccrualTenor,//StringTenorToPeriod(ibor.floatingFrequency),
                        calendar,
                        businessDayConvention,
                        DateGenerationRule::Forward,
                        false);
                    auto quote = std::make_shared<IRSQuote>(quoteDate, startDate, maturityDate, ibor.bid, ibor.ask,
                        fixedAccrualTenor, floatingAccrualTenor, index, dayCounterFixed,
                        dayCounterFloating, conventionFixed, conventionFloating, businessDayConvention, fixedAccrualTenor, floatingAccrualTenor, maturityTenor);
                    if (!quote)
                    {
                        throw std::invalid_argument(" Quote not valide");

                    }
                    iBORQuotes.push_back(quote);
                    break;
                }
                default:
                    break;
                }

            };
            const Curve& discountCurve = DiscountCurveCalibration();
            IBORBootstrapper iBORBootstrapper{ iBORQuotes,referenceDate,dayCounterCurve,conventionCurve,discountCurve };
            return iBORBootstrapper.curveBuilder();


        }
        TEST_METHOD(IBORBootstrapperCurveConstruction)
        {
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
            Date quoteDate(25, 11, 2026);
            TARGETCalendar calendar;
           // Date startDate = calendar.adjust(QuoteDate + 2, businessDayConvention);  //     startDate= Spot(J+2)          

            std::shared_ptr<const IBORIndex> index = std::make_shared<Euribor3M>(dayCounterIndex, conventionIndex);

            std::string path = "C:/Users/kkjea/source/repos/QuantLibrary/Data/Market/IBORBootstrapper_MarketQuotes.csv";
            std::vector<CsvReader::IBORMarketData> iBORDatas = CsvReader::readIBOR(path);
            std::vector<std::shared_ptr<const MarketQuote>> iBORQuotes;
            for (std::size_t i=0; i < iBORDatas.size(); ++i)
            {
                const auto& ibor = iBORDatas[i];
                Period maturityTenor = StringTenorToPeriod(ibor.maturityTenor);               
              
                switch (ibor.typeQuote)
                {
                case QuoteType::Deposit:
                {
                    const Date startDate = (i == 0)
                        ? referenceDate
                        : calendar.adjust(quoteDate + 2, businessDayConvention);
                                      
                   // Date startDate = calendar.adjust(quoteDate, businessDayConvention); //     startDate= Spot(J+2) 
                    Date maturityDate = calendar.adjust(quoteDate.addPeriod(maturityTenor), businessDayConvention);
                    auto quote = std::make_shared<DepositQuote>(quoteDate, startDate, maturityDate, ibor.bid, ibor.ask, "EURIBOR 3M", dayCounterFixed, conventionFixed, businessDayConvention,maturityTenor);
                    if (!quote)
                    {
                        throw std::invalid_argument(" Quote not valide");

                    }
                    iBORQuotes.push_back(quote);
                    break;
                }
                case QuoteType::FRA:
                { 
                Date quoteDateAdj = calendar.adjust(quoteDate, businessDayConvention);
                Period startTenor = StringTenorToPeriod(ibor.startTenor);
                Date startDate = calendar.adjust(quoteDate, businessDayConvention); //     startDate= Spot(J+2) 
                Date maturityDate = calendar.adjust(quoteDate.addPeriod(maturityTenor), businessDayConvention);
                auto quote = std::make_shared<FRAQuote>(quoteDate, startDate, maturityDate, ibor.bid, ibor.ask, "EURIBOR 3M", dayCounterFixed, conventionFixed, businessDayConvention,startTenor,maturityTenor);
                if (!quote)
                {
                    throw std::invalid_argument(" Quote not valide");

                }
                iBORQuotes.push_back(quote);
                break;
                }
                case QuoteType::Swap:
                {
                   // Period maturityDate = StringTenorToPeriod(ibor.maturityTenor);
                    Period fixedAccrualTenor = StringTenorToPeriod(ibor.fixedFrequency);
                    Period floatingAccrualTenor = StringTenorToPeriod(ibor.floatingFrequency);
                    Date startDate = calendar.adjust(quoteDate, businessDayConvention); //     startDate= Spot(J+2) 
                    Date maturityDate = calendar.adjust(quoteDate.addPeriod(maturityTenor), businessDayConvention);
                    Schedule scheduleFixed(
                        startDate,
                        maturityDate,
                        fixedAccrualTenor,// StringTenorToPeriod(ibor.fixedFrequency),
                        calendar,
                        businessDayConvention,
                        DateGenerationRule::Forward,
                        false );
                    Schedule scheduleFloating(
                        startDate,
                        maturityDate,
                        floatingAccrualTenor,//StringTenorToPeriod(ibor.floatingFrequency),
                        calendar,
                        businessDayConvention,
                        DateGenerationRule::Forward,
                        false);
                    auto quote = std::make_shared<IRSQuote>(quoteDate, startDate, maturityDate, ibor.bid, ibor.ask,
                         fixedAccrualTenor, floatingAccrualTenor, index, dayCounterFixed,
                        dayCounterFloating, conventionFixed, conventionFloating, businessDayConvention, fixedAccrualTenor, floatingAccrualTenor,maturityTenor);
                    if (!quote)
                    {
                        throw std::invalid_argument(" Quote not valide");

                    }
                    iBORQuotes.push_back(quote);
                    break;
                }
                default:
                    break;
                }
                               
            };
            const Curve& discountCurve = DiscountCurveCalibration();
            IBORBootstrapper iBORBootstrapper{ iBORQuotes,referenceDate,dayCounterCurve,conventionCurve,discountCurve};
           Curve curve=  iBORBootstrapper.curveBuilder();

        }

        TEST_METHOD(RepricingInstrumentWithIBORBootstrapperCurve)
        {
            const Curve& discountCurve = DiscountCurveCalibration();
            const Curve& forwardCurve = ForwardCurveCalibration();


        }
    };
}