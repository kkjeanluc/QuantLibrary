#pragma once
#include <functional>

namespace Quant {

    class RootFinder {
    public:
        static double bisectionParam(
            const std::function<double(double)>& function,
            double lowerBound=0.5,
            double upperBound=1.50,
            double tolerance = 1e-10,
            unsigned int maxIterations = 100
        );

        static double bisectionFunction(
            const std::function<double(double)>& function,
            double lowerBound = 0.5,
            double upperBound = 1.50,
            double tolerance = 1e-10,
            unsigned int maxIterations = 100
        );
    };

}

