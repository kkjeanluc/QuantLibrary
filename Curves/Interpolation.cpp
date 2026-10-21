#include "interpolation.h"
#include <cmath>
#include <stdexcept>
namespace Quant
{
	 
    Curve Interpolation::linear(const Curve& curve, const CurveGrid& curveGrid, DayCounter::DayCountConvention convention)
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
            const double time = periodConversion(
                period,
                curve.referenceDate(),
                convention);

            // Extrapolation interdite sous la premiere maturite
            if (time < points.front().time)
            {
                throw std::out_of_range(
                    "Cannot extrapolate below the first curve point");
            }

            // Extrapolation constante au-dessus de la derniere maturite
            if (time > points.back().time)
            {
                const Date maturity =
                    curve.referenceDate().addPeriod(period);
                CurvePoint point(
                    maturity,
                    time,
                    extrapolateLinear(curve, time));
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
            
            const Date maturity =curve.referenceDate().addPeriod(period);
            CurvePoint point(
                maturity,
                time,
                value);
            interpolatedPoints.push_back(point);
        }

        return Curve(interpolatedPoints,curve.referenceDate());
    }
    Curve Interpolation::logLinear(const Curve& curve, const CurveGrid& curveGrid, DayCounter::DayCountConvention convention)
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
            const double time = periodConversion(
                period,
                curve.referenceDate(),
                convention);

            // Extrapolation interdite sous la premiere maturite
            if (time < points.front().time)
            {
                throw std::out_of_range(
                    "Cannot extrapolate below the first curve point");
            }

            // Extrapolation a taux forward constant
            if (time > points.back().time)
            {

                const Date maturity = curve.referenceDate().addPeriod(period);
                CurvePoint point(
                    maturity,
                    time,
                    extrapolateLogLinear(curve, time));
                
                interpolatedPoints.push_back(point);
                continue;
            }

            // Maturity already present in the curve
            if (curve.findMaturity(time))
            {
                interpolatedPoints.push_back(curve.findPoint(time));
                continue;
            }

            // Interpolation between the two boundary points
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


            const Date maturity = curve.referenceDate().addPeriod(period);
            CurvePoint point(
                maturity,
                time,
                value);

            interpolatedPoints.push_back(point);
        }

        return Curve(interpolatedPoints, curve.referenceDate());
    }

    double Interpolation::logLinear(const Curve& curve, double time)
    {
        if (curve.size() == 0)
        {
            throw std::invalid_argument(
                "Cannot interpolate an empty curve");
        }

        const auto& points = curve.curve();

        if (time < points.front().time)
        {
            throw std::out_of_range(
                "Cannot extrapolate below the first curve point");
        }

        // Maturité déjà présente : on retourne directement sa valeur.
        if (curve.findMaturity(time))
        {
            return curve.findPoint(time).value;
        }

        // Extrapolation après le dernier point.
        if (time > points.back().time)
        {
            return extrapolateLogLinear(curve, time);
        }

        // Interpolation entre les deux points encadrants.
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

        return std::exp(
            std::log(prev.value)
            + weight * (std::log(next.value) - std::log(prev.value))
        );
    }
    double Interpolation::logLinear(const Curve& curve, const Date& date, DayCounter::DayCountConvention convention)
    {
        if (curve.findMaturity(date)) {
            return curve.findPoint(date).value;
        }

        const DayCounter dayCounter;

        const double time = dayCounter.yearFraction(curve.referenceDate(), date, convention);

            return logLinear(curve, time);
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
    
    double Interpolation::periodConversion(const Period& period,const Date& referenceDate, DayCounter::DayCountConvention convention)
    {
        const Date maturity = referenceDate.addPeriod(period);


        const DayCounter dayCounter;

        return dayCounter.yearFraction(
            referenceDate,
            maturity,
            convention);
    }
}

