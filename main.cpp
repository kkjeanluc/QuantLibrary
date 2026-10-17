// QuantLibrary.cpp : Ce fichier contient la fonction 'main'. L'exécution du programme commence et se termine à cet endroit.
//
//#include "Market/MarketData.h"
#include "Market/YieldCurve.h"
#include "Payoffs/EuropeanPayoff.h"
#include "Products/Option.h"
#include "Pricing/Pricer.h"
#include "Models/BlackScholesModel.h"
#include <iostream>
#include <vector>
#include <memory>

int main()
{

    std::vector<Quant::YieldPoint> Points =
    {
        { 1.0,0.01},
        { 2.0,0.025},
        { 3.0,0.030},
        { 5.0,0.038},
        { 7.0,0.043},
        { 8.0,0.055},
        { 10.0,0.06},
        { 30.0,0.1},
    };

    
    Quant::DayCounter dayCounter;
    Quant::YieldCurve curve(Points);
    Quant::MarketData marketdata(100, 0.2, 0.05, 105.0);
    std::unique_ptr<Quant::Payoff> callpayoff = std::make_unique<Quant::EuropeanPayoff>(100.0, Quant::OptionType::Call);
    Quant::Option callOption(Quant::Date(31, 8, 2027), std::move(callpayoff), "USD", "EUR");

    Quant::BlackScholesModel BS;
    BS.price(callOption, marketdata, curve, dayCounter);
        
    std::cout << "le prix de l'option est: " << BS.price(callOption, marketdata, curve, dayCounter) <<  '\n';

        //std::cout<< "Ceci est la date du Call:"<<callOption.optionPayoff() (110.0) <<'\n';

        /*Quant::CallPayoff call(100.0);
        std::cout << "Spot est 100: " << call(100.15) << '\n';
        std::cout << "Spot est 80: " <<call (80.0) << '\n';
        std::unique_ptr<Quant::Payoff> payoff = std::make_unique<Quant::CallPayoff>(100.0);
        std::cout << "Spot est 90: " << (*payoff)(120.20) <<'\n';

        std::vector<Quant::YieldPoint> Points =
        {
            { 1.0,0.01},
            { 2.0,0.025},
            { 3.0,0.030},
            { 5.0,0.038},
            { 7.0,0.043},
            { 8.0,0.055},
            { 10.0,0.06},
            { 30.0,0.1},
        };
        Quant::YieldCurve Curve(Points);

        Curve.add({ 4.0,0.033 });
        Curve.add({ 50.0,0.15 });
        for (const auto& point : Curve.curve())
        {
            std::cout << point.maturity << " " << point.rate << '\n';
        };
        */
}

