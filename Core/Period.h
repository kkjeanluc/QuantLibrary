#pragma once
#include <string>
namespace Quant
{
	enum class UnitPeriod
	{
		D,
		W,
		M,
		Y

	};
	class Period
	{
	public:
		Period(int length, UnitPeriod periodicity);
		int length() const;		
		 UnitPeriod periodicity() const;
		 std::string periodicityToString() const;
		 std::string periodToString() const;
	
	private:
		int length_;
		UnitPeriod periodicity_;
	};
}
