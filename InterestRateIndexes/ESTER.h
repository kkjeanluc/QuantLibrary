#pragma once
#include "OvernightIndex.h"
namespace Quant
{
	class ESTER : public OvernightIndex
	{
		ESTER(const DayCounter& daCount);
	};
}