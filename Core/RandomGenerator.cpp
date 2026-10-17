#include "RandomGenerator.h"
namespace Quant 
{
	RandomGenerator::RandomGenerator(unsigned int seed) :
		rng_(seed),
		normal_(0.0, 1.0)
	{
	};
	double RandomGenerator::normal()
	{
		return normal_(rng_);
	}
}
