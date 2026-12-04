#include "Curve.h"
#include <algorithm>
#include <stdexcept>
#include <cmath>
#include "Interpolation.h"
namespace Quant
{
	Curve::Curve(const std::vector<CurvePoint>& curve, const Date& referenceDate, const DayCounter& dayCounter, DayCounter::DayCountConvention convention, CurveType type):
		curve_(curve), referenceDate_(referenceDate), dayCounter_(dayCounter), convention_(convention),type_(type){}
	
	const std::vector<CurvePoint>& Curve::curve() const
	{
		return curve_;
	}
	const Date& Curve::referenceDate() const
	{
		return referenceDate_;
	}

	const DayCounter& Curve::dayCounter() const
	{
		return dayCounter_;
	}

	CurveType Curve::type() const
	{
		return type_;
	}

	 DayCounter::DayCountConvention Curve::convention() const
	{
		return convention_;
	}
	void Curve::addPoint(const CurvePoint& point)
	{
		if (findMaturity(point.maturity))
		{
			throw std::invalid_argument(
				"Curve::addPoint: maturity already exists."
			);
		}

		curve_.push_back(point);

		std::sort(curve_.begin(), curve_.end(),
			[](const CurvePoint& a, const CurvePoint& b)
			{
				return a.time < b.time;
			});
	}
	void Curve::removePoint(double time)
	{
		const double tolerance = 1e-10;

		for (auto i = curve_.begin(); i != curve_.end(); ++i)
		{
			if (std::abs(i->time - time) < tolerance)
			{
				curve_.erase(i);
				return;
			}
		}
	}
	CurvePoint Curve::findPoint(const Date& date) const
	{
		for (const auto& point : curve_) {
			if (point.maturity == date) {
				return point;
			}
		}

		throw std::out_of_range(
			"Curve::findPoint: maturity date not found."
		);
	}
	 
	 CurvePoint Curve::findPoint(double time) const
	 {
		 const double tolerance = 1e-10;

		 auto it = std::lower_bound(
			 curve_.begin(),
			 curve_.end(),
			 time,
			 [](const CurvePoint& point, double t)
			 {
				 return point.time < t;
			 });

		 if (it != curve_.end() &&
			 std::abs(it->time - time) < tolerance)
		 {
			 return *it;
		 }

		 if (it != curve_.begin())
		 {
			 auto prev = it - 1;

			 if (std::abs(prev->time - time) < tolerance)
			 {
				 return *prev;
			 }
		 }

		 throw std::out_of_range("Curve point not found");
	 }

	 bool Curve::findMaturity(double time) const
	 {
		 const double tolerance = 1e-10;

		 auto it = std::lower_bound(
			 curve_.begin(),
			 curve_.end(),
			 time,
			 [](const CurvePoint& point, double t)
			 {
				 return point.time < t;
			 });

		 if (it != curve_.end() &&
			 std::abs(it->time - time) < tolerance)
		 {
			 return true;
		 }

		 // Vérifier également le point précédent :
		 // le point le plus proche peut se situer juste avant time.
		 if (it != curve_.begin())
		 {
			 --it;

			 if (std::abs(it->time - time) < tolerance)
				 return true;
		 }

		 return false;
	 }

	 bool Curve::findMaturity(const Date& date) const
	 {
		 auto it = std::find_if(
			 curve_.begin(),
			 curve_.end(),
			 [&date](const CurvePoint& point)
			 {
				 return point.maturity == date;
			 });

		 return it != curve_.end();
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

	 const double Curve::valueAt(const Date& date) const
	 {

		if (type_ ==CurveType::DiscountFactor)
		 {
		 
		 if (this->findMaturity(date))
		 {
			 return  this->findPoint(date).value;

		 }
		 else
		 {
			 return Interpolation::logLinear(*this, date);
		 };
		}
		 else  
		 {
			 if (this->findMaturity(date))
			 {
				 return  this->findPoint(date).value;

			 }
			 else
			 {
				 return Interpolation::linear(*this, date);
			 };

		 }

	 }



}