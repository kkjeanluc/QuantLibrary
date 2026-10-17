#pragma once
#include "PricingMethod.h"
#include "Models/PricingModel.h"
namespace Quant 
{
	class AnalyticMethod : public PricingMethod
	{public:
		virtual double price(const PricingModel& model ) const = 0;
	};

	
}
