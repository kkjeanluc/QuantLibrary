#include "Period.h"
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
}