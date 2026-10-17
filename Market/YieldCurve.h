#pragma once
#include <vector>
namespace Quant
{
	struct YieldPoint
	{
		double maturity{};
		double rate{};

	};

	class YieldCurve
	{
	public:
		explicit YieldCurve(const std::vector<YieldPoint>& curve);
		const double rate(double maturity) const;
		void add(const YieldPoint& Point) ;
		void remove(double maturity);
		const std::vector<YieldPoint>& curve()const;
		
	private:
		std::vector<YieldPoint> curve_;
		
	};
}
