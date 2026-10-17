#include "Instrument.h"
#include <stdexcept>
namespace Quant
{
	Instrument::Instrument(const Date& startDate, const Date& maturityDate, double nominal, const std::string& name):
		startDate_(startDate),
		maturityDate_(maturityDate),
		nominal_(nominal),
		name_(name) 
	{
		if (maturityDate<startDate )
		{
			throw std::invalid_argument("Instrument: maturity date must be after start date.");
		}
		if (nominal_ <= 0.0)
		{
			throw std::invalid_argument(
				"Instrument: nominal must be positive.");
		}
	
	}
	const Date& Instrument::maturityDate() const 
	{		
		return maturityDate_;
	}
	const Date& Instrument::startDate() const
	{
		return startDate_;
	}


	 double Instrument::nominal() const
	{
		return nominal_;
	}
	
	 const std::string& Instrument::name() const
	 {
		 return name_;
	 };
}