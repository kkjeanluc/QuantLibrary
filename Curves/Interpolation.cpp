#include "interpolation.h"
#include <cmath>
#include <stdexcept>
namespace Quant
{
	 
    Curve Interpolation::linear(const Curve& curve,const CurveGrid& curveGrid)
    {
        if (curve.size() == 0)
        {
            throw std::invalid_argument(
                "Cannot interpolate an empty curve");
        }

        std::vector<CurvePoint> interpolatedPoints;
        const auto& points = curve.curve();

        for (std::size_t i = 0; i < curveGrid.size(); ++i)
        {
            const Period& period = curveGrid[i];
            const double time = periodConversion(period);

            // Extrapolation interdite sous la premiere maturite
            if (time < points.front().time)
            {
                throw std::out_of_range(
                    "Cannot extrapolate below the first curve point");
            }

            // Extrapolation constante au-dessus de la derniere maturite
            if (time > points.back().time)
            {
                CurvePoint point;
                point.time = time;
                point.value = extrapolateLinear(curve, time);

                interpolatedPoints.push_back(point);
                continue;
            }

            // Maturite deja presente dans la courbe
            if (curve.findMaturity(time))
            {
                interpolatedPoints.push_back(curve.findPoint(time));
                continue;
            }

            // Interpolation entre les deux points encadrants
            const CurvePoint prev = curve.prevPoint(time);
            const CurvePoint next = curve.nextPoint(time);

            const double value =
                prev.value
                + ((time - prev.time) / (next.time - prev.time))
                * (next.value - prev.value);

            CurvePoint point;
            point.time = time;
            point.value = value;

            interpolatedPoints.push_back(point);
        }

        return Curve(interpolatedPoints,curve.referenceDate());
    }
    Curve Interpolation::logLinear(const Curve& curve,const CurveGrid& curveGrid)
    {
        if (curve.size() == 0)
        {
            throw std::invalid_argument(
                "Cannot interpolate an empty curve");
        }

        std::vector<CurvePoint> interpolatedPoints;
        const auto& points = curve.curve();

        for (std::size_t i = 0; i < curveGrid.size(); ++i)
        {
            const Period& period = curveGrid[i];
            const double time = periodConversion(period);

            // Extrapolation interdite sous la premiere maturite
            if (time < points.front().time)
            {
                throw std::out_of_range(
                    "Cannot extrapolate below the first curve point");
            }

            // Extrapolation a taux forward constant
            if (time > points.back().time)
            {
                CurvePoint point;
                point.time = time;
                point.value = extrapolateLogLinear(curve, time);

                interpolatedPoints.push_back(point);
                continue;
            }

            // Maturite deja presente dans la courbe
            if (curve.findMaturity(time))
            {
                interpolatedPoints.push_back(curve.findPoint(time));
                continue;
            }

            // Interpolation entre les deux points encadrants
            const CurvePoint prev = curve.prevPoint(time);
            const CurvePoint next = curve.nextPoint(time);

            if (prev.value <= 0.0 || next.value <= 0.0)
            {
                throw std::domain_error(
                    "Log-linear interpolation requires positive values");
            }

            if (next.time <= prev.time)
            {
                throw std::invalid_argument(
                    "Curve maturities must be strictly increasing");
            }

            const double weight =
                (time - prev.time) / (next.time - prev.time);

            const double value =
                std::exp(
                    std::log(prev.value)
                    + weight * (
                        std::log(next.value) - std::log(prev.value)
                        )
                );

            CurvePoint point;
            point.time = time;
            point.value = value;

            interpolatedPoints.push_back(point);
        }

        return Curve(interpolatedPoints, curve.referenceDate());
    }
    double Interpolation::extrapolateLinear(const Curve& curve,double time)
    {
        const auto& points = curve.curve();

        if (points.empty())
        {
            throw std::invalid_argument(
                "Cannot extrapolate an empty curve");
        }

        return points.back().value;
    }
    double Interpolation::extrapolateLogLinear(const Curve& curve,double time)
    {
        const auto& points = curve.curve();

        if (points.size() < 2)
        {
            throw std::invalid_argument(
                "Log-linear extrapolation requires at least two curve points");
        }

        const CurvePoint& prev = points[points.size() - 2];
        const CurvePoint& last = points.back();

        if (prev.value <= 0.0 || last.value <= 0.0)
        {
            throw std::domain_error(
                "Log-linear extrapolation requires positive values");
        }

        if (last.time <= prev.time)
        {
            throw std::invalid_argument(
                "Curve maturities must be strictly increasing");
        }

        const double forward =
            -(std::log(last.value) - std::log(prev.value))
            / (last.time - prev.time);

        return last.value * std::exp(-forward * (time - last.time));
    }
    
    double Interpolation::periodConversion(const Period& period) 
	{

		switch (period.periodicity())
		{
		case UnitPeriod::D:
            return static_cast<double>(period.length()) / 365.0;
		case UnitPeriod::W:
            return static_cast<double>(period.length()) * 7 / 365.0;
		case UnitPeriod::M:
			return  static_cast<double>(period.length()) / 12.0;
		default:
            return static_cast<double>(period.length());
		}
        throw std::invalid_argument("Unknown period unit");
	}
}