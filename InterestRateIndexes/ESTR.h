#pragma once
#include "OvernightIndex.h"
namespace Quant
{
	class ESTR : public OvernightIndex
	{
	public:
		explicit ESTR(const DayCounter& daCount);
	};
}