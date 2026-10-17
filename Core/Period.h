#pragma once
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
	
	private:
		int length_;
		UnitPeriod periodicity_;
	};
}
