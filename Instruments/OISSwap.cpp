#include "OISSwap.h"
#include "Curves/Interpolation.h"
#include <cmath>
#include <stdexcept>

namespace Quant {

    OISSwap::OISSwap(
        const FixedLeg& fixedLeg,
        const OvernightLeg& overnightLeg,
        double nominal,
        const Curve& discountCurve)
        : fixedLeg_(fixedLeg),
        overnightLeg_(overnightLeg),
        nominal_(nominal),
        discountCurve_(discountCurve)
    {
        if (!std::isfinite(nominal_) || nominal_ <= 0.0) {
            throw std::invalid_argument(
                "OISSwap: nominal must be positive and finite."
            );
        }
    }
    double OISSwap::npv() const
    {
        const auto fixedCashFlows =
            fixedLeg_.coupons(nominal_);

        double pvFixed = 0.0;
        for (const auto& cashFlow : fixedCashFlows) {
            const double df = Interpolation::logLinear(
                discountCurve_,
                cashFlow.paymentDate,
                DayCounter::DayCountConvention::Actual360
            );

            pvFixed += cashFlow.couponAmount * df;
        }
        const auto& dates = overnightLeg_.schedule().adjustedDates();

        double pvOvernight = 0.0;

        for (std::size_t i = 0; i + 1 < dates.size(); ++i) {
            const auto periods = overnightLeg_.projectRatePeriods(
                dates[i],
                dates[i + 1],
                discountCurve_
            );

            const auto cashFlow = overnightLeg_.coupon(
                nominal_,
                dates[i],
                dates[i + 1],
                dates[i + 1],
                periods);
            

            const double df = Interpolation::logLinear(
                discountCurve_,
                cashFlow.paymentDate,
                DayCounter::DayCountConvention::Actual360
            );

            pvOvernight += cashFlow.couponAmount * df;
        }

        return pvFixed - pvOvernight;
    }

    double OISSwap::npv(const Curve& curve) const
    {
        // 1. Valorisation de la jambe fixe
        const auto fixedCashFlows = fixedLeg_.coupons(nominal_);

        double pvFixed = 0.0;

        for (const auto& cashFlow : fixedCashFlows)
        {
            const double df = Interpolation::logLinear(
                curve,
                cashFlow.paymentDate,
                DayCounter::DayCountConvention::Actual360
            );

            pvFixed += cashFlow.couponAmount * df;
        }


        // 2. Valorisation de la jambe overnight
        const auto& dates = overnightLeg_.schedule().adjustedDates();

        double pvOvernight = 0.0;

        for (std::size_t i = 0; i + 1 < dates.size(); ++i)
        {
            // Génération et projection des périodes overnight
            const auto periods = overnightLeg_.projectRatePeriods(
                dates[i],
                dates[i + 1],
                curve
            );

            // Calcul du coupon overnight composé
            const auto cashFlow = overnightLeg_.coupon(
                nominal_,
                dates[i],
                dates[i + 1],
                dates[i + 1],
                periods
                
            );

            // Actualisation du coupon
            const double df = Interpolation::logLinear(
                curve,
                cashFlow.paymentDate,
                DayCounter::DayCountConvention::Actual360
            );

            pvOvernight += cashFlow.couponAmount * df;
        }


        // 3. NPV du swap : réception fixe - paiement overnight
        return pvFixed - pvOvernight;
    }
}
