#pragma once
#include "OvernightIndex.h"
namespace Quant
{
	class ESTR : public OvernightIndex
	{
	public:
		 ESTR(const DayCounter& dayCounter,DayCounter::DayCountConvention convention);
	};
}