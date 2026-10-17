#pragma once
#include "Core/Date.h"
#include <string>
namespace Quant 
{
	class Instrument
	{
	public:
		Instrument(const Date& startDate, const Date& maturityDate, double nominal, const std::string& name);
		virtual ~Instrument()=default;
		const Date& maturityDate() const ;
		const Date& startDate() const;
		double nominal() const;
		const std::string& name() const;
		virtual std::string type() const = 0;

	private:
		Date startDate_;
		Date maturityDate_;
		double nominal_;
		std::string name_;

	};

}
