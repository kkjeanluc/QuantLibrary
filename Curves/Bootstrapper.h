#pragma once
#include "Curve.h"
#include "Market/Quotes/MarketQuote.h"
#include <vector>
#include <memory>
namespace Quant
{
	class Bootstrapper
	{
	public:
		Bootstrapper(const std::vector<std::shared_ptr<const MarketQuote>>& marketQuote):
			marketQuote_(marketQuote)
		{
		};
		virtual Curve curveBuilder()const = 0;		
		virtual ~Bootstrapper() = default;
	protected:
		const std::vector<std::shared_ptr<const MarketQuote>>& marketQuotes() const
		{
			return marketQuote_;
		}
	private:
		std::vector<std::shared_ptr<const MarketQuote>> marketQuote_;
	};
}
