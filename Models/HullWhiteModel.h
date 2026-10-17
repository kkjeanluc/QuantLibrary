#pragma once
#include "PricingModel.h"
#include "Core/RandomGenerator.h"
namespace Quant 
{ class HullWhiteModel :public PricingModel

{
public:
	HullWhiteModel(double meanReversion, double volatility, RandomGenerator& randomN);
	double meanReversion() const;	
	double volatility() const;
	double A(double t, double T) const;
	double B(double t, double T) const;
	double discountBond() const;
	double factorVariance(double t, double T ) const;
	double factorSolution_Y(double t, double T, double x_t);
	

private:
	double meanReversion_;
	double volatility_;
	RandomGenerator& randomN_;

};


}
