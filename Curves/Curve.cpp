#include "Curve.h"
#include <algorithm>
#include <stdexcept>
namespace Quant
{
	Curve::Curve(const std::vector<CurvePoint>& curve, const Date& referenceDate):
		curve_(curve), referenceDate_(referenceDate) {}
	
	const std::vector<CurvePoint>& Curve::curve() const
	{
		return curve_;
	}
	const Date& Curve::referenceDate() const
	{
		return referenceDate_;
	}
	void Curve::addPoint(const CurvePoint& point)
	{
		curve_.push_back(point);

		std::sort(curve_.begin(), curve_.end(),
			[](const CurvePoint& a, const CurvePoint& b)
			{
				return a.time < b.time;
			});
	}
	void Curve::removePoint(double time)
	{
		for (auto i = curve_.begin();i != curve_.end();i++)
		{
			if (i->time == time)
			{
				curve_.erase(i);
				return;

			}

		}
	}
	 CurvePoint Curve::findPoint(double time)  const
	{
		auto it = std::lower_bound(
			curve_.begin(),
			curve_.end(),
			time,
			[](const CurvePoint& a, double time)

			{
				return a.time < time;
			});

		if (it != curve_.end() && it->time == time)
		{		
			return *it;
		}

		throw std::out_of_range("Curve point not found");
	}

	 bool Curve::findMaturity(double time)  const
	{
		auto it = std::lower_bound(
			curve_.begin(),
			curve_.end(),
			time,
			[](const CurvePoint& a, double time)

			{
				return a.time < time;
			});

		if (it != curve_.end() && it->time == time)
		{
			return true;
		}

		return false;// std::out_of_range("Curve point not found");
	}
	 CurvePoint Curve::nextPoint(double time)  const
	{
		auto it = std::lower_bound(
			curve_.begin(),
			curve_.end(),
			time,
			[](const CurvePoint& a, double time)

			{
				return a.time < time;
			});

		if (it == curve_.end())
		{
			throw std::out_of_range("No next Point for this Maturity");
		}

		return *it;
	}

	 CurvePoint Curve::prevPoint(double time)  const
	{
		auto it = std::lower_bound(
			curve_.begin(),
			curve_.end(),
			time,
			[](const CurvePoint& a, double time)

			{
				return a.time < time;
			});

		if (it == curve_.begin())
		{
			throw std::out_of_range("No previous point for this Maturity");
		}
		--it;
		return *it;
	}
	 std::size_t Curve::size() const
	 {
		 return curve_.size();
	 }
}