#pragma once
#include <vector>
#include "FixedLeg.h"
#include "OvernightLeg.h"
#include "Curves/Curve.h"

namespace Quant {

    class OISSwap {
    public:
        OISSwap(
            const FixedLeg& fixedLeg,
            const OvernightLeg& overnightLeg,
            double nominal,
            const Curve& discountCurve
        );

        double npv() const;
        double fixedLegNPV() const;
        double floatingLegNPV() const;
        double fixedLegNPV(const Curve& curve ) const;
        double floatingLegNPV(const Curve& curve) const;
        double npv(const Curve& curve) const;
    private:
        FixedLeg fixedLeg_;
        OvernightLeg overnightLeg_;
        double nominal_;
        Curve discountCurve_;
    };

}

