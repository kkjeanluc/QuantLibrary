
#include "RootFinder.h"

#include <cmath>
#include <stdexcept>

namespace Quant {

    double RootFinder::bisectionParam(
        const std::function<double(double)>& function,
        double lowerBound,
        double upperBound,
        double tolerance,
        unsigned int maxIterations)
    {
        // 1. Validate inputs
        if (!function) {
            throw std::invalid_argument(
                "RootFinder: function is empty."
            );
        }


        if (!std::isfinite(lowerBound) ||
            !std::isfinite(upperBound) ||
            lowerBound >= upperBound) {
            throw std::invalid_argument(
                "RootFinder: invalid search interval."
            );
        }

        if (!std::isfinite(tolerance) || tolerance <= 0.0) {
            throw std::invalid_argument(
                "RootFinder: tolerance must be positive and finite."
            );
        }

        if (maxIterations == 0) {
            throw std::invalid_argument(
                "RootFinder: maxIterations must be positive."
            );
        }

        // 2. Evaluate function at interval boundaries
        double fLower = function(lowerBound);
        double fUpper = function(upperBound);

        if (!std::isfinite(fLower) || !std::isfinite(fUpper)) {
            throw std::runtime_error(
                "RootFinder: non-finite function value at interval boundaries."
            );
        }

        if (fLower * fUpper > 0.0)
        {
            throw std::invalid_argument(
                "Bisection: function must have opposite signs at bounds."
            );
        }
        // 3. Check whether a boundary is already a root
        if (fLower == 0.0) {
            return lowerBound;
        }

        if (fUpper == 0.0) {
            return upperBound;
        }

        // 4. Check that the root is bracketed
        if (std::signbit(fLower) == std::signbit(fUpper)) {
            throw std::invalid_argument(
                "RootFinder: function values at boundaries "
                "must have opposite signs."
            );
        }

        // 5. Bisection iterations
        for (unsigned int iteration = 0;
            iteration < maxIterations;
            ++iteration)
        {
            const double midpoint =
                lowerBound + (upperBound - lowerBound) / 2.0;

            // Check floating-point precision
            if (midpoint == lowerBound || midpoint == upperBound) {
                return midpoint;
            }

            const double fMidpoint = function(midpoint);

            if (!std::isfinite(fMidpoint)) {
                throw std::runtime_error(
                    "RootFinder: non-finite function value during iteration."
                );
            }

            // Exact root
            if (fMidpoint == 0.0) {
                return midpoint;
            }

            // Convergence criterion
            if ((upperBound - lowerBound) <= tolerance) {
                return midpoint;
            }

            // Keep the interval containing the root
            if (std::signbit(fMidpoint) == std::signbit(fLower)) {
                lowerBound = midpoint;
                fLower = fMidpoint;
            }
            else {
                upperBound = midpoint;
                fUpper = fMidpoint;
            }
        }

        throw std::runtime_error(
            "RootFinder: bisection did not converge."
        );
    }

    double RootFinder::bisectionFunction(
        const std::function<double(double)>& function,
        double lowerBound,
        double upperBound,
        double tolerance,
        unsigned int maxIterations)
    {
        // 1. Validate inputs
        if (!function) {
            throw std::invalid_argument(
                "RootFinder: function is empty."
            );
        }


        if (!std::isfinite(lowerBound) ||
            !std::isfinite(upperBound) ||
            lowerBound >= upperBound) {
            throw std::invalid_argument(
                "RootFinder: invalid search interval."
            );
        }

        if (!std::isfinite(tolerance) || tolerance <= 0.0) {
            throw std::invalid_argument(
                "RootFinder: tolerance must be positive and finite."
            );
        }

        if (maxIterations == 0) {
            throw std::invalid_argument(
                "RootFinder: maxIterations must be positive."
            );
        }

        // 2. Evaluate function at interval boundaries
        double fLower = function(lowerBound);
        double fUpper = function(upperBound);

        if (!std::isfinite(fLower) || !std::isfinite(fUpper)) {
            throw std::runtime_error(
                "RootFinder: non-finite function value at interval boundaries."
            );
        }

        if (fLower * fUpper > 0.0)
        {
            throw std::invalid_argument(
                "Bisection: function must have opposite signs at bounds."
            );
        }
        // 3. Check whether a boundary is already a root
        if (fLower == 0.0) {
            return lowerBound;
        }

        if (fUpper == 0.0) {
            return upperBound;
        }

        // 4. Check that the root is bracketed
        if (std::signbit(fLower) == std::signbit(fUpper)) {
            throw std::invalid_argument(
                "RootFinder: function values at boundaries "
                "must have opposite signs."
            );
        }

        // 5. Bisection iterations
        for (unsigned int iteration = 0;
            iteration < maxIterations;
            ++iteration)
        {
            const double midpoint =
                lowerBound + (upperBound - lowerBound) / 2.0;

            // Check floating-point precision
            if (midpoint == lowerBound || midpoint == upperBound) {
                return midpoint;
            }

            const double fMidpoint = function(midpoint);

            if (!std::isfinite(fMidpoint)) {
                throw std::runtime_error(
                    "RootFinder: non-finite function value during iteration."
                );
            }

            // Exact root
            if (fMidpoint == 0.0) {
                return midpoint;
            }

            // Convergence criterion based on function residual
            if (std::abs(fMidpoint) <= tolerance) {
                return midpoint;
            }

            // Keep the interval containing the root
            if (std::signbit(fMidpoint) == std::signbit(fLower)) {
                lowerBound = midpoint;
                fLower = fMidpoint;
            }
            else {
                upperBound = midpoint;
                fUpper = fMidpoint;
            }
        }

        throw std::runtime_error(
            "RootFinder: bisection did not converge."
        );
    }

}

