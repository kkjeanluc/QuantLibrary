
#include "Market/Helpers/IRSHelper.h"
#include"Curves/Curve.h"
#include <stdexcept>
#include "Instruments/FixedLeg.h"
#include "Instruments/floatingLeg.h"
#include "Instruments/IRS.h"
#include "Math/RootFinder.h"
#include <cmath>
#include <iostream>
namespace Quant 
{
    IRSHelper::IRSHelper(
        const IRSQuote& iRS,
        const Curve& forwardCurve,
        const Curve& discountCurve,
        const Schedule& scheduleFixLeg,
        const Schedule& scheduleFloatLeg,
        double lowerBound,
        double upperBound,
        double tolerance,
        unsigned int maxIterations) :
        iRSQuote_(iRS),
        forwardCurve_(forwardCurve),
        discountCurve_(discountCurve),
        scheduleFixLeg_(scheduleFixLeg),
        scheduleFloatLeg_(scheduleFloatLeg),
        lowerBound_(lowerBound),
        upperBound_(upperBound),
        tolerance_(tolerance),
        maxIterations_(maxIterations)
    {

        if (lowerBound_ >= upperBound_)
        {
            throw std::invalid_argument(
                "OISHelper: lowerBound must be lower than upperBound."
            );
        }

        if (tolerance_ <= 0.0 || !std::isfinite(tolerance_))
        {
            throw std::invalid_argument(
                "OISHelper: tolerance must be positive and finite."
            );
        }

        if (maxIterations_ == 0)
        {
            throw std::invalid_argument(
                "OISHelper: maxIterations must be positive."
            );
        }

        if (!(discountCurve_.referenceDate() < iRSQuote_.quoteMaturity()))
        {
            throw std::invalid_argument(
                "OISHelper: maturity must be after curve reference date."
            );
        }

        if (!(forwardCurve_.referenceDate() < iRSQuote_.quoteMaturity()))
        {
            throw std::invalid_argument(
                "OISHelper: maturity must be after curve reference date."
            );
        }
    }
    
    CurvePoint IRSHelper::curvePoint() const
    {
        FixedLeg fixedLeg{ scheduleFixLeg_,iRSQuote_.mid(),iRSQuote_.fixedLegDayCounter(),iRSQuote_.fixedConvention() };
        FloatingLeg floatingLeg{ scheduleFloatLeg_,iRSQuote_.floatingLegDayCounter(),iRSQuote_.floatingConvention(),iRSQuote_.index()};
        IRS iRS{ fixedLeg ,floatingLeg ,1.0,forwardCurve_,discountCurve_ };


        const Date& maturity = iRSQuote_.quoteMaturity();
        double time = forwardCurve_.dayCounter().yearFraction(forwardCurve_.referenceDate(), maturity, forwardCurve_.convention());

        //function to be evaluate
        auto objective = [&](double candidateDF)
            {
                Curve trialCurve = forwardCurve_;

                trialCurve.addPoint(
                    CurvePoint{ maturity, time, candidateDF }
                );

                IRS trialIRS{
                    fixedLeg,
                    floatingLeg,
                    1.0,
                    trialCurve,
                    discountCurve_
                };

                return trialIRS.npv();
            };

        double  discountFactor = RootFinder::bisectionParam(objective, lowerBound_, upperBound_, tolerance_, maxIterations_);

       // double calibrationResidual = objective(discountFactor);

        //std::cout << "IRS maturity: " << maturity << '\n';
        //std::cout << "Calibrated DF: " << discountFactor << '\n';
        //std::cout << "Calibration NPV: " << calibrationResidual << '\n';


        return CurvePoint{ maturity,time, discountFactor };

    }
        
        
}