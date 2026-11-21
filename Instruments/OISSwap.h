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
        double npv(const Curve& curve) const;
    private:
        FixedLeg fixedLeg_;
        OvernightLeg overnightLeg_;
        double nominal_;
        const Curve& discountCurve_;
    };

}

