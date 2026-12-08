
#pragma once
#include "Curves/CurveValidator.h"
#include <string>
#include <vector>
#include <fstream>
#include <iomanip>
#include <stdexcept>

namespace Quant
{
    class CalibrationResultsExporter
    {
    public:

        static void exportRateToCsv(
            const std::string& filePath,
            const std::vector<CurveReconstructingResult>& results)
        {
            std::ofstream file(filePath.c_str());

            if (!file.is_open())
            {
                throw std::runtime_error(
                    "Unable to open calibration results file: "
                    + filePath);
            }

            // En-tête CSV
            file << "CurveName;"
                << "OriginalDF;"
                << "ReconstructDF;"
                << "AbsoluResidual;"
                << "RelativeResidual;"
                << "AbsResidualTetResult;"
                << "AbsResidualTol;"
                << "RelativeResidualTetResult;"
                << "RelativeResidualTol\n";

            file << std::setprecision(16);

            for (const auto& result : results)
            {
                file << escapeCsv(result.curveName) << ";"
                    << result.originalDF << ";"
                    << result.reconstructDF << ";"
                    << result.absoluResidual << ";"
                    << result.relativeResidual << ";"
                    << result.absResidualTetResult << ";"
                    << result.absResidualTol << ";"
                    << boolToString(result.absResidualTetResult) << ";"
                    << result.absResidualTol << ";"
                    << boolToString(result.relativeResidualTetResult) << ";"
                    << result.relativeResidualTol
                    << "\n";
            }

            if (!file.good())
            {
                throw std::runtime_error(
                    "Error while writing calibration results.");
            }

            file.close();
        }


        static void exportDFToCsv(
            const std::string& filePath,
            const std::vector<RepricingResult>& results)
        {
            std::ofstream file(filePath.c_str());

            if (!file.is_open())
            {
                throw std::runtime_error(
                    "Unable to open calibration results file: "
                    + filePath);
            }

            // En-tête CSV
            file << "Instrument;"
                << "StartTenor;"
                << "MaturityTenor;"
                << "Index;"
                << "MarketQuote;"
                << "ModelQuote;"
                << "AbsoluteResidual;"
                << "RelativeResidual;"
                << "AbsoluteResidualTest;"
                << "AbsoluteResidualTolerance;"
                << "RelativeResidualTest;"
                << "RelativeResidualTolerance\n";

            file << std::setprecision(16);

            for (const auto& result : results)
            {
                file << escapeCsv(result.instrument) << ";"
                    << escapeCsv(result.startTenor) << ";"
                    << escapeCsv(result.maturityTenor) << ";"
                    << escapeCsv(result.indexName) << ";"
                    << result.marketQuote << ";"
                    << result.modelQuote << ";"
                    << result.absoluResidual << ";"
                    << result.relativeResidual << ";"
                    << boolToString(result.absResidualTetResult) << ";"
                    << result.absResidualTol << ";"
                    << boolToString(result.relativeResidualTetResult) << ";"
                    << result.relativeResidualTol
                    << "\n";
            }

            if (!file.good())
            {
                throw std::runtime_error(
                    "Error while writing calibration results.");
            }

            file.close();
        }

    private:

        static std::string escapeCsv(const std::string& value)
        {
            std::string result = "\"";

            for (char c : value)
            {
                if (c == '"')
                    result += "\"\"";
                else
                    result += c;
            }

            result += "\"";

            return result;
        }

        static std::string boolToString(bool value)
        {
            return value ? "TRUE" : "FALSE";
        }
    };
}


