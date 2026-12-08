#include "CurveValidator.h"
#include "InterChangeCurve.h"
#include "Instruments/IRS.h"
#include "Instruments/Deposit.h"
#include "Instruments/FRA.h"
#include "Instruments/OISSwap.h"
#include "Market/Quotes/OISQuote.h"
#include "Market/Quotes/FRAQuote.h"
#include "Market/Quotes/DepositQuote.h"
#include "Market/Quotes/IRSQuote.h"
#include "Market/Helpers/OISHelper.h"
#include "InterestRateIndexes/Euribor3M.h"
#include "InterestRateIndexes/ESTR.h"
#include "InterestRateIndexes/OvernightIndex.h"
#include "Core/TARGETCalendar.h"
#include "Core/Schedule.h"
#include "Math/RootFinder.h"
#include "Utilities/CalibrationResultsExporter.h"
#include <cmath>
#include <memory>
#include <algorithm>
#include <stdexcept>
#include <iostream>

namespace Quant 
{
	std::vector<CurveReconstructingResult> CurveValidator::validateRateCurve(
		const Curve& discountFactorCurve)
	{
		Curve rateCurve=InterChangeCurve::discountToRateCurve(discountFactorCurve);
		Curve discountCurve = InterChangeCurve::rateToDiscountCurve(rateCurve);

		std::vector<CurveReconstructingResult> results;
		const std::string curveName = "validateRateCurve";
		constexpr double toleranceAbs = 1e-10;
		constexpr double toleranceRel = 1e-08;

		for (const auto& point: discountFactorCurve.curve())		{
			
			double originalDF= point.value;
			
			if (originalDF <= 0.0)
			{
				throw std::invalid_argument(
					"Discount factor must be positive");
			}
			if (point.time==0.0) // traitement du point d'origine
			{
				double reconstructDF = point.value;
				double absoluResidual = originalDF - reconstructDF;
				double relativeResidual = absoluResidual / originalDF;
				bool absResidualTetResult = std::abs(absoluResidual) <= toleranceAbs;
				bool relativeResidualTetResult = std::abs(relativeResidual) <= toleranceRel;
				CurveReconstructingResult r{ curveName,originalDF,reconstructDF,absoluResidual,relativeResidual,absResidualTetResult,toleranceAbs,relativeResidualTetResult,toleranceRel };
				results.push_back(r);
			}
			else
			{
			double reconstructDF= discountCurve.valueAt(point.maturity);
			double absoluResidual = originalDF - reconstructDF;// point.value - discountCurve.valueAt(point.maturity);
			double relativeResidual = absoluResidual / originalDF;
			bool absResidualTetResult = std::abs(absoluResidual)<= toleranceAbs;
			bool relativeResidualTetResult = std::abs(relativeResidual) <= toleranceRel;
			CurveReconstructingResult r{ curveName,originalDF,reconstructDF,absoluResidual,relativeResidual,absResidualTetResult,toleranceAbs,relativeResidualTetResult,toleranceRel };
			results.push_back(r);
			}
		}
		
		return results;
		 
	}

	std::vector<RepricingResult>  CurveValidator::validateForwardCurve(
		const std::vector<std::shared_ptr<const MarketQuote>>& quotes, const Curve& forwardCurve, const Curve& discountCurve)
	{
		 double toleranceAbs = 1e-10;
		 double toleranceRel = 1e-08;
		std::shared_ptr<Calendar> calendar = std::make_shared<TARGETCalendar>();
		DayCounter::DayCountConvention conventionIndex = DayCounter::DayCountConvention::Actual360;
		DayCounter dayCountIndex;
		std::shared_ptr<IBORIndex> euribor_3M = std::make_shared<Euribor3M>(dayCountIndex, conventionIndex);
		std::shared_ptr<OvernightIndex> ester = std::make_shared<ESTR>(dayCountIndex, conventionIndex);
		std::vector<RepricingResult> results;
		results.reserve(quotes.size());
		
		for (const auto& quote : quotes)
		{
			switch (quote->quoteType())
			{
			case QuoteType::Deposit: // Calcul de la quote modèle Deposit
			{
				const auto* depositQuote = dynamic_cast<const DepositQuote*>(quote.get());
				if (!depositQuote)
				{
					throw std::invalid_argument("The quote cannot be cast to DepositQuote");
				}
				Date startDate = calendar->adjust(depositQuote->quoteStartDate(), depositQuote->businessDayConvention());
				Date maturityDate = calendar->adjust(depositQuote->quoteMaturity(), depositQuote->businessDayConvention());

				auto quoteAdj = *depositQuote;
				quoteAdj.setDates(startDate, maturityDate);

				double df1 = forwardCurve.valueAt(quoteAdj.quoteStartDate());
				double df2 = forwardCurve.valueAt(quoteAdj.quoteMaturity());
				double alpha = quoteAdj.yearFraction();
				
				double marketQuote = quoteAdj.mid();
				if (!std::isfinite(marketQuote))
				{
					throw std::invalid_argument(
						"Market quote is not finite");
				}
				const double denominator =
					std::max(std::abs(marketQuote), 1e-8);
				double modelQuote = (df1 / df2 - 1) / alpha;
				double absoluResidual = marketQuote - modelQuote;
				double relativeResidual = absoluResidual / denominator;
				bool absResidualTetResult = std::abs(absoluResidual) <= toleranceAbs;
				bool relativeResidualTetResult = std::abs(relativeResidual) <= toleranceRel;
				RepricingResult r{ quoteAdj.quoteTypeInString(),"N/A",quoteAdj.maturityTenor().periodToString(),quoteAdj.indexName(),marketQuote,modelQuote,absoluResidual,relativeResidual,absResidualTetResult,toleranceAbs,relativeResidualTetResult,toleranceRel};
				results.push_back(r);
				break;
			}

			case QuoteType::FRA: // Calcul de la quote modèle Forward
			{
				const auto* fRAQuote = dynamic_cast<const FRAQuote*>(quote.get());
				if (!fRAQuote)
				{
					throw std::invalid_argument("The quote cannot be cast to FRAQuote");	}

				Date startDate = calendar->adjust(fRAQuote->quoteStartDate(), fRAQuote->businessDayConvention());
				Date maturityDate = calendar->adjust(fRAQuote->quoteMaturity(), fRAQuote->businessDayConvention());

				auto quoteAdj = *fRAQuote;
				quoteAdj.setDates(startDate, maturityDate);				

				double df1 = forwardCurve.findPoint(quoteAdj.quoteStartDate()).value;
				double df2 = forwardCurve.findPoint(quoteAdj.quoteMaturity()).value;
				double alpha = quoteAdj.yearFraction();

				double marketQuote = quoteAdj.mid();
				if (!std::isfinite(marketQuote))
				{
					throw std::invalid_argument(
						"Market quote is not finite");
				}
				const double denominator =
					std::max(std::abs(marketQuote), 1e-8);
				double modelQuote = (df1 / df2 - 1) / alpha;
				double absoluResidual = marketQuote - modelQuote;
				double relativeResidual = absoluResidual / denominator;
				bool absResidualTetResult = std::abs(absoluResidual) <= toleranceAbs;
				bool relativeResidualTetResult = std::abs(relativeResidual) <= toleranceRel;
				RepricingResult r{ quoteAdj.quoteTypeInString(),quoteAdj.startTenor().periodToString(),quoteAdj.maturityTenor().periodToString(),quoteAdj.indexName(),marketQuote,modelQuote,absoluResidual,relativeResidual,absResidualTetResult,toleranceAbs,relativeResidualTetResult,toleranceRel };
				results.push_back(r);

				break;

			}
			case QuoteType::Swap: // Calcul de la quote modèle IRS
			{
				const auto* iRSQuote = dynamic_cast<const IRSQuote*>(quote.get());
				if (!iRSQuote)
				{
					throw std::invalid_argument("The quote cannot be cast to IRSQuote");
				}
				Date startDate = calendar->adjust(iRSQuote->quoteStartDate(), iRSQuote->businessDayConvention());
				Date maturityDate = calendar->adjust(iRSQuote->quoteMaturity(), iRSQuote->businessDayConvention());

				auto quoteAdj = *iRSQuote;
				quoteAdj.setDates(startDate, maturityDate);

				Schedule scheduleFixed{ quoteAdj.quoteStartDate(),quoteAdj.quoteMaturity(),quoteAdj.fixedAccrualFrequency(),*calendar,quoteAdj.businessDayConvention()};
				Schedule scheduleFloating{ quoteAdj.quoteStartDate(),quoteAdj.quoteMaturity(),quoteAdj.floatingAccrualFrequency(),*calendar,quoteAdj.businessDayConvention()};
				FloatingLeg floatingLeg{ scheduleFloating ,dayCountIndex ,conventionIndex,euribor_3M };

				auto function = [&](double rate)
					{
						IRS IRS(FixedLeg{ scheduleFixed ,rate,quoteAdj.fixedLegDayCounter() ,quoteAdj.fixedConvention() }, floatingLeg, 1.0, forwardCurve, discountCurve);


						return IRS.npv();
					};
				double lowerBound = 0.01;
				double upperBound = 0.10;
				const double fLower = function(lowerBound);
				const double fUpper = function(upperBound);

				if (fLower * fUpper > 0.0)
				{
					throw std::runtime_error(
						"IRS par rate is not bracketed");
				}

				double root = RootFinder::bisectionParam(function, lowerBound, upperBound, 1.e-12, 10000);

				double marketQuote = quoteAdj.mid();
				if (!std::isfinite(marketQuote))
				{
					throw std::invalid_argument(
						"Market quote is not finite");
				}
				const double denominator =
					std::max(std::abs(marketQuote), 1e-8);
				double modelQuote = root;
				double absoluResidual = marketQuote - modelQuote;
				double relativeResidual = absoluResidual / denominator;
				bool absResidualTetResult = std::abs(absoluResidual) <= toleranceAbs;
				bool relativeResidualTetResult = std::abs(relativeResidual) <= toleranceRel;
				RepricingResult r{ quoteAdj.quoteTypeInString(),"N/A",quoteAdj.maturityTenor().periodToString(),quoteAdj.index()->name(),marketQuote,modelQuote,absoluResidual,relativeResidual,absResidualTetResult,toleranceAbs,relativeResidualTetResult,toleranceRel };
				results.push_back(r);
				break;
			}
			}
		}
			
			return results;
	}
	 
	//std::vector<RepricingResult>  CurveValidator::validateOISCurve(
		//const std::vector<std::shared_ptr< const MarketQuote>>& quotes,const Curve& discountCurve)
		std::vector<RepricingResult>  CurveValidator::validateOISCurve(
			const std::vector<std::shared_ptr<const MarketQuote>>& quotes, const Curve& discountCurve)
	 {
			double toleranceAbs = 1e-10;
			double toleranceRel = 1e-08;
		std::shared_ptr<Calendar> calendar = std::make_shared<TARGETCalendar>();
		DayCounter::DayCountConvention conventionIndex = DayCounter::DayCountConvention::Actual360;
		DayCounter dayCountIndex;
		std::shared_ptr<OvernightIndex> ester = std::make_shared<ESTR>(dayCountIndex, conventionIndex);
		std::vector<RepricingResult> results;

		results.reserve(quotes.size());
		for (const auto& quote : quotes)

		{
			if (quote->quoteType() == QuoteType::OIS)
			{
				const auto* oISQuote = dynamic_cast<const OISQuote*>(quote.get());
				if (!oISQuote)
				{
					throw std::invalid_argument("The quote cannot be cast to OISQuote");
				}
				Period fixedTenor{ 1,UnitPeriod::Y };
				Period floatingTenor{ 3,UnitPeriod::M };

				Date startDate = calendar->adjust(oISQuote->quoteStartDate(), oISQuote->businessDayConvention());
				Date maturityDate = calendar->adjust(oISQuote->quoteMaturity(), oISQuote->businessDayConvention());

				auto quoteAdj = *oISQuote;
				quoteAdj.setDates(startDate, maturityDate);

				Schedule scheduleFixed{ quoteAdj.quoteStartDate(),quoteAdj.quoteMaturity(),quoteAdj.fixedAccrualFrequency(),*calendar,quoteAdj.businessDayConvention()};
				Schedule scheduleFloating{ quoteAdj.quoteStartDate(),quoteAdj.quoteMaturity(),quoteAdj.floatingPaymentFrequency(),*calendar,quoteAdj.businessDayConvention()};
				OvernightLeg overnightLeg{ scheduleFloating,dayCountIndex,conventionIndex,ester };

				auto function = [&](double rate)
					{
						OISSwap oIS(FixedLeg{ scheduleFixed,rate,quoteAdj.fixedLegDayCounter() ,quoteAdj.fixedConvention() }, overnightLeg, 1.0, discountCurve);

						return oIS.npv();
					};
				double lowerBound = 0.01;
				double upperBound = 0.10;
				const double fLower = function(lowerBound);
				const double fUpper = function(upperBound);

				if (fLower * fUpper > 0.0)
				{
					throw std::runtime_error(
						"OIS par rate is not bracketed");
				}

				double root = RootFinder::bisectionFunction(function, lowerBound, upperBound, 1.e-15, 100);
				
				double marketQuote = quoteAdj.mid();
				if (!std::isfinite(marketQuote))
				{
					throw std::invalid_argument(
						"Market quote is not finite");
				}
				
				const double denominator =
					std::max(std::abs(marketQuote), 1e-8);
				double modelQuote = root;
				double absoluResidual = marketQuote - modelQuote;
				double relativeResidual = absoluResidual / denominator;
				bool absResidualTetResult = std::abs(absoluResidual) <= toleranceAbs;
				bool relativeResidualTetResult = std::abs(relativeResidual) <= toleranceRel;
				RepricingResult r{ quoteAdj.quoteTypeInString(),"N/A",quoteAdj.maturityTenor().periodToString(),quoteAdj.index()->name(),marketQuote,modelQuote,absoluResidual,relativeResidual,absResidualTetResult,toleranceAbs,relativeResidualTetResult,toleranceRel};
				results.push_back(r);

			}
			else
			{
				throw std::invalid_argument("Only OIS instrument are required for OIS Curve validation");
			}
		}

		return results;
	
	 }
	

}