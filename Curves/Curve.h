#pragma once
#include <vector>
#include "Core/Date.h"
#include <cstddef>
namespace Quant 
{
	struct CurvePoint
	{
		double time;
		double value;

	};

	class Curve 
	{
	public:
		Curve(const std::vector<CurvePoint>& curve, const Date& referenceDate);
		 virtual ~Curve() = default;
		 //virtual double value(double time) const = 0;
		 const std::vector<CurvePoint>& curve() const;
		 void addPoint(const CurvePoint& point);
		 void removePoint(double time);
		  bool findMaturity(double time) const;
		  CurvePoint findPoint(double time) const;
		  CurvePoint nextPoint(double time) const;
		  CurvePoint prevPoint(double time) const;
		  std::size_t size() const;
		  const Date& referenceDate() const;

	private:
		 std::vector<CurvePoint> curve_;
		 Date referenceDate_;
		
	
	};
}
