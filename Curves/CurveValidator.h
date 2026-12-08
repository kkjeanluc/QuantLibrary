#pragma once
#include <string>
#include "Market/Quotes/MarketQuote.h"
#include "Curves/Curve.h"
#include <memory>
#include <vector>
namespace Quant
{
	struct RepricingResult
	{
		std::string instrument;
		std::string startTenor;
		std::string maturityTenor;
		std::string indexName;		
		double marketQuote;
		double modelQuote;
		double absoluResidual;
		double relativeResidual;
		bool absResidualTetResult;
		double absResidualTol;
		bool relativeResidualTetResult;
		double relativeResidualTol;
	};
	struct CurveReconstructingResult
	{
		std::string curveName;
		double originalDF;
		double reconstructDF;
		double absoluResidual;
		double relativeResidual;
		bool absResidualTetResult;
		double absResidualTol;
		bool relativeResidualTetResult;
		double relativeResidualTol;

	};

	class CurveValidator 
	{
	public:
		static std::vector<CurveReconstructingResult> validateRateCurve(const Curve& discountFactorCurve);
		static std::vector<RepricingResult>  validateOISCurve(const std::vector<std::shared_ptr<const MarketQuote>>& quotes,const Curve& discountCurve);
		static std::vector<RepricingResult>  validateForwardCurve(const std::vector<std::shared_ptr< const MarketQuote>>& quotes,const Curve& forwardCurve,const Curve& discountCurve);
	private:
		CurveValidator() = delete;
		
	};
}
