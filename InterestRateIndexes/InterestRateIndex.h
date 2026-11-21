#pragma once
#include <string>
#include "Core/DayCounter.h"
#include "Core/Calendar.h"
#include <memory>
namespace Quant 
{
	class InterestRateIndex 
	{
	public:
		InterestRateIndex(const std::string& name, 
			const std::string& currency, 
			const DayCounter& dayCounter, 
			DayCounter::DayCountConvention convention,
			std::shared_ptr< const Calendar> calendar);
		virtual ~InterestRateIndex() = default;
		const std::string& name() const;
		const std::string& currency() const;
		const DayCounter& dayCounter() const;
		 DayCounter::DayCountConvention convention () const ;
		std::shared_ptr< const Calendar> calendar() const;
	private:
		std::string name_;
		std::string currency_;
		DayCounter dayCounter_;
		DayCounter::DayCountConvention convention_;
		std::shared_ptr< const Calendar> calendar_;

	};

}
