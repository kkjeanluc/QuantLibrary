# QuantLibrary

**A C++ quantitative finance library for interest rate curve construction, calibration and derivatives pricing.**

QuantLibrary is a personal quantitative finance project focused on the implementation of financial models, numerical methods and pricing tools in modern C++.

The project aims to provide a modular and extensible framework for interest rate modelling, curve construction and derivatives valuation.

It is currently under active development.

## Objectives

The main objectives of QuantLibrary are:

- To build and calibrate market interest rate curves.
- To implement a multi-curve framework for interest rate derivatives.
- To develop interest rate models, starting with the Hull-White model.
- To implement additional pricing models for different classes of financial instruments.
- To explore and compare numerical methods for derivatives valuation.
- To develop a reusable, modular and testable C++ quantitative library.

## Current Features

### Interest Rate Curves

- �STR OIS curve construction and bootstrap.
- Euribor 3M forward curve construction.
- Market instruments including deposits, FRAs and interest rate swaps.
- Curve interpolation and maturity grid generation.
- Multi-curve framework separating projection and discounting curves.

### Calibration and Pricing

- Sequential bootstrap calibration.
- Instrument repricing and calibration residual analysis.
- Discounting and floating-rate cash flow valuation.
- Separation between forward curve and discount curve in IRS valuation.

### Software Architecture

![QuantLibrary Architecture](Docs/Images/quantlibrary-architecture.webp)

The library is designed around modular components:

- Market data and quotes
- Financial instruments and helpers
- Yield curves and curve utilities
- Bootstrap and calibration engines
- Interpolation methods
- Pricing and valuation components

## Roadmap

### Interest Rate Modelling

The next major objective is the implementation of the **Hull-White one-factor model (HW1F)**, including:

- Short-rate dynamics and mean reversion.
- Model parameter calibration.
- Interest rate tree construction.
- Pricing of interest rate derivatives.

Further interest rate models will be considered, such as:

- Hull-White two-factor model
- Black-Scholes and Black-76 frameworks
- Bachelier model
- SABR model
- Other stochastic volatility and interest rate models

### Numerical Methods

QuantLibrary aims to support several numerical approaches for pricing and model valuation:

- Analytical and closed-form pricing where available.
- Numerical integration.
- Binomial and trinomial trees.
- Monte Carlo simulation.
- Finite-difference methods.

The objective is to compare numerical methods in terms of accuracy, convergence, computational cost and suitability for different financial products.

### Future Extensions

- Model calibration frameworks.
- Bermudan and European option pricing.
- Swaptions and other interest rate derivatives.
- Sensitivity and risk calculations.
- Numerical validation and benchmarking tools.

## Technology

- **Language:** C++
- **Development environment:** Visual Studio
- **Version control:** Git / GitHub

## Project Status

QuantLibrary is an ongoing learning and development project.

The curve construction, bootstrap calibration and multi-curve repricing components are currently implemented and being developed further.

Interest rate models, numerical pricing engines and additional valuation methods are part of the development roadmap.

## Disclaimer

This project is intended for educational, research and personal development purposes.

It is not a production-ready pricing or risk management system.

## Author

Developed as a personal quantitative finance and C++ project.
