#pragma once
#include "Curve.h"
#include "Instruments/Instrument.h"
#include <vector>
#include <memory>
namespace Quant
{
	class Bootstrapper
	{
	public:
		virtual Curve bootstrap(const std::vector<std::shared_ptr<const Instrument>>& instruments) const = 0;
		virtual ~Bootstrapper() = default;
	};
}
