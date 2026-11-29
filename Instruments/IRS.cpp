#include "IRS.h"
#include "Curves/Interpolation.h"
#include <cmath>
#include <stdexcept>
namespace Quant
{

    IRS::IRS(
        const FixedLeg& fixedLeg,
        const FloatingLeg& floatingLeg,
        double nominal,
        const Curve& forwardCurve,
        const Curve& discountCurve)
        :fixedLeg_(fixedLeg),
        floatingLeg_(floatingLeg),
        nominal_(nominal),
        forwardCurve_(forwardCurve),
        discountCurve_(discountCurve)
    {
        if (!std::isfinite(nominal_) || nominal_ <= 0.0) {
            throw std::invalid_argument(
                "OISSwap: nominal must be positive and finite."
            );
        }
    }

    double IRS::fixedLegNPV() const
    {
        const auto fixedCashFlows =
            fixedLeg_.coupons(nominal_);

        double pvFixed = 0.0;
        for (const auto& cashFlow : fixedCashFlows) {
            const double df = Interpolation::logLinear(
                discountCurve_,
                cashFlow.paymentDate

            );

            pvFixed += cashFlow.couponAmount * df;
        }
        return pvFixed;
    }

    double IRS::floatingLegNPV() const
    {
        const auto& dates = floatingLeg_.schedule().adjustedDates();

        double pvFloating = 0.0;

        for (std::size_t i = 0; i + 1 < dates.size(); ++i) {
            const auto rate = floatingLeg_.projectFloatingRate(
                dates[i],
                dates[i + 1],
                forwardCurve_
            );

            const auto cashFlow = floatingLeg_.coupon(
                nominal_,
                dates[i],
                dates[i + 1],
                dates[i + 1],
                rate);


            const double df = Interpolation::logLinear(
                discountCurve_,
                cashFlow.paymentDate
            );

            pvFloating += cashFlow.couponAmount * df;
        }
        return pvFloating;
    }
    double IRS::npv() const
    {

        return fixedLegNPV() - floatingLegNPV();

    }

    double IRS::fixedLegNPV(const Curve& curve) const
    {
        //  Valorisation de la jambe fixe
        const auto fixedCashFlows = fixedLeg_.coupons(nominal_);

        double pvFixed = 0.0;

        for (const auto& cashFlow : fixedCashFlows)
        {
            const double df = Interpolation::logLinear(
                curve,
                cashFlow.paymentDate
            );

            pvFixed += cashFlow.couponAmount * df;
        }
        return pvFixed;

    }


    double IRS::floatingLegNPV(const Curve& curve) const
    {
        // 2. Valorisation de la jambe overnight
        const auto& dates = floatingLeg_.schedule().adjustedDates();

        double pvOvernight = 0.0;

        for (std::size_t i = 0; i + 1 < dates.size(); ++i)
        {
            // Génération et projection des périodes overnight
            const auto periods = floatingLeg_.projectFloatingRate(
                dates[i],
                dates[i + 1],
                curve
            );

            // Calcul du coupon overnight composé
            const auto cashFlow = floatingLeg_.coupon(
                nominal_,
                dates[i],
                dates[i + 1],
                dates[i + 1],
                periods

            );

            // Actualisation du coupon
            const double df = Interpolation::logLinear(
                curve,
                cashFlow.paymentDate
            );

            pvOvernight += cashFlow.couponAmount * df;
        }
        return pvOvernight;
    }



    double IRS::npv(const Curve& curve) const
    {
        //NPV du swap : réception fixe - paiement overnight
        return fixedLegNPV(curve) - floatingLegNPV(curve);

    }

}
