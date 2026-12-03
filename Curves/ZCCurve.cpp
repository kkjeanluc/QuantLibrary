#include "ZCCurve.h"
#include <algorithm>
#include <cmath>
#include <stdexcept>
namespace Quant 
{
	 ZCCurve::ZCCurve(const Curve& curve): curve_(curve) 
	 {
		 if (curve_.curve().empty())
		 {
			 throw std::runtime_error("DF curve is empty");
		 }
		 zCCurve_ = zCCurve();
	 }

	
	  std::vector<YieldPoint> ZCCurve::zCCurve()const
	 {
		 std::vector<YieldPoint> yieldPoints;
		 
		 for (const auto& yieldPoint : curve_.curve())

		 {
			 if (yieldPoint.time <= 0.0 || yieldPoint.value <= 0.0)
			 {
				 throw std::invalid_argument(" The yieldPoint is not valid");
			 }				
			 
			 auto zCRate = -std::log(yieldPoint.value) / yieldPoint.time;
			 auto maturity = yieldPoint.maturity;
			 yieldPoints.push_back(YieldPoint{ maturity,zCRate });

		 }
		 if (yieldPoints.empty())
		 {
			 throw std::runtime_error("Zero curve is empty");
		 }
		 return yieldPoints;
	 }
	 double ZCCurve::zCRate(Date maturity)  const
	{
		const auto& yieldPoints = zCCurve_;

		auto it= std::lower_bound(
			yieldPoints.begin(),
			yieldPoints.end(),
			maturity, 
			[](const YieldPoint& a, Date maturity)
			
			{
				return a.maturity < maturity;
			});


		if ( it == yieldPoints.end())
		{
			return yieldPoints.back().zCRate;//extrapolation à taux zéro constant
		}		
		if (it == yieldPoints.begin() || it->maturity == maturity)
		{
			return it->zCRate;
		}
		auto prev = it - 1;
		double interMatSearch = curve_.dayCounter().yearFraction( prev->maturity, maturity, curve_.convention());
		double interMat = curve_.dayCounter().yearFraction( prev->maturity,it->maturity, curve_.convention());
		if (interMat <= 0.0)
		{
			throw std::runtime_error("Invalid interpolation interval");
		}
		const double weight = interMatSearch / interMat;
		return prev->zCRate+ weight* (it->zCRate - prev->zCRate); // interpolation linéaire si pas de date dans la courbe
	};

	const Curve& ZCCurve::discountFactorCurve()const
	{
		return curve_;
	};
	
}