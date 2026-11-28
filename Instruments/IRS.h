#pragma once
#include <vector>
#include "FixedLeg.h"
#include "FloatingLeg.h"
#include "Curves/Curve.h"
namespace Quant
{
	class IRS 
	{
    public:
        IRS(
            const FixedLeg& fixedLeg,
            const FloatingLeg& floatingLeg,
            double nominal,
            const Curve& forwardCurve,
            const Curve& discountCurve
        );

        double npv() const;
        double fixedLegNPV() const;
        double floatingLegNPV() const;
        double fixedLegNPV(const Curve& curve) const;
        double floatingLegNPV(const Curve& curve) const;
        double npv(const Curve& curve) const;
    private:
        FixedLeg fixedLeg_;
        FloatingLeg floatingLeg_;
        double nominal_;
        Curve forwardCurve_;
        Curve discountCurve_;
    };
}
