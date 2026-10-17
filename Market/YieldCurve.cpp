#include "YieldCurve.h"
#include <algorithm>
namespace Quant 
{
	YieldCurve::YieldCurve(const std::vector<YieldPoint>& curve)
	{
		for (const auto& point :curve)
		
		{
			add(point);
		}	
	}
	const double YieldCurve::rate(double maturity)  const
	{
		auto it= std::lower_bound(
			curve_.begin(), 
			curve_.end(), 
			maturity, 
			[](const YieldPoint& a, double maturity)
			
			{
				return a.maturity < maturity;
			});


		if ( it == curve_.end())
		{
			return curve_.back().rate;
		}		
		if (it == curve_.begin() || it->maturity == maturity)
		{
			return it->rate;
		}

		auto prev = it - 1;
		return prev->rate+((maturity - prev->maturity) /(it->maturity - prev->maturity))* (it->rate - prev->rate);	
	};


	void YieldCurve::add(const YieldPoint& yieldPoint)
	{
		curve_.push_back(yieldPoint);

		std::sort(curve_.begin(), curve_.end(),
		[](const YieldPoint& a, const YieldPoint& b)
		{
				return a.maturity < b.maturity;
		});	
	};
	void YieldCurve::remove(double maturity)

	{
		for (auto i=curve_.begin();i!=curve_.end();i++)
		{
			if (i->maturity== maturity) 
			{
				curve_.erase(i);
				return;

			}

		}
		
	};
	const std::vector<YieldPoint>& YieldCurve::curve()const 
	{
		return curve_;
	};
}