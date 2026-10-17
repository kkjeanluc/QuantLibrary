#pragma once
#include <random>
namespace Quant 
{
	class RandomGenerator 
	{
	public:
		explicit RandomGenerator(unsigned int seed);
		double normal();
	private:
		std::mt19937 rng_;
		std::normal_distribution<double> normal_;
	
	};

}
