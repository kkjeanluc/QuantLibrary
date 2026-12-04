#pragma once
#include <vector>
#include "Core/Date.h"
#include "Core/DayCounter.h"
#include <cstddef>
namespace Quant 
{
	struct CurvePoint
	{
		Date maturity;
		double time;
		double value;
		CurvePoint(const Date& maturity, double time, double value)
			: maturity(maturity), time(time), value(value)
		{
		}
	
	};
	enum class CurveType
	{
		DiscountFactor,
		ZeroRate

	};
	class Curve 
	{
	public:
		Curve(const std::vector<CurvePoint>& curve, const Date& referenceDate,const DayCounter& dayCounter, DayCounter::DayCountConvention convention, CurveType type=CurveType::DiscountFactor);
		 virtual ~Curve() = default;
		 //virtual double value(double time) const = 0;
		 const std::vector<CurvePoint>& curve() const;
		 void addPoint(const CurvePoint& point);
		 void removePoint(double time);
		  bool findMaturity(double time) const;
		  bool findMaturity(const Date& date) const;
		  CurvePoint findPoint(double time) const;
		  CurvePoint findPoint(const Date& date) const;
		 const double valueAt(const Date& date) const;// trouve le DF/rate de la courbe avec interpolation Loglinéaire: DF/lineaire: rate	
		  CurvePoint nextPoint(double time) const;
		  CurvePoint prevPoint(double time) const;
		  std::size_t size() const;
		  const Date& referenceDate() const;
		  DayCounter::DayCountConvention convention() const;
		  const DayCounter& dayCounter() const;
		   CurveType type() const;

	private:
		 std::vector<CurvePoint> curve_;
		 Date referenceDate_;
		 DayCounter dayCounter_;
		 DayCounter::DayCountConvention convention_;
		 CurveType type_;
		
	
	};
}
