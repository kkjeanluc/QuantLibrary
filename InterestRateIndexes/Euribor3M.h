#pragma once
#include "IBORIndex.h"
#include "Core/DayCounter.h"
namespace Quant 
{
	class Euribor3M : public IBORIndex
	{
	public:
		Euribor3M(const DayCounter& dayCounter, DayCounter::DayCountConvention convention);
	};
}
