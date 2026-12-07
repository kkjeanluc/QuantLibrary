#include "Period.h"
#include <string>
#include <stdexcept>
namespace Quant
{
	Period::Period(int length, UnitPeriod periodicity) :
		length_(length),
		periodicity_(periodicity) 
	{
	};
	UnitPeriod Period::periodicity() const
	{
		return periodicity_;
	}
	int Period::length() const
	{
		return length_;
	}


	std::string Period::periodToString() const
	{
		return std::to_string(length()) + periodicityToString();
	}

	std::string Period::periodicityToString() const
	{
		switch (periodicity_)
		{
		case UnitPeriod::D: return "D";
		case UnitPeriod::W: return "W";
		case UnitPeriod::M: return "M";
		case UnitPeriod::Y: return "Y";
		}

		throw std::invalid_argument("Unknown period unit");
	}
}