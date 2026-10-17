#include "HullWhiteModel.h"
#include <cmath>
#include <random>
namespace  Quant
{
	HullWhiteModel::HullWhiteModel(double meanReversion, double volatility, RandomGenerator& randomN):
		meanReversion_(meanReversion),
		volatility_(volatility),
		randomN_(randomN){}
	double HullWhiteModel::meanReversion() const
	{
		return meanReversion_;	}

	double HullWhiteModel::volatility() const
	{
		return volatility_;
	}
	double HullWhiteModel::factorVariance(double t, double T) const
	{
		return (volatility_* volatility_)/(2.0* meanReversion_)*(1-std::exp(-2*meanReversion_*(T-t)));
	}
	
	double HullWhiteModel::factorSolution_Y(double t, double T, double x_t)
	{
		double Z = randomN_.normal();
		return x_t* std::exp( -meanReversion_ * (T - t))+ std::sqrt(HullWhiteModel::factorVariance(t, T))*Z;
	}
	
}