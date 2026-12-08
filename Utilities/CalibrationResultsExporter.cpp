/*#include "CalibrationResultsExporter.h"
#include "Curves/CurveValidator.h"
#include <fstream>
#include <iomanip>
#include <sstream>
#include <stdexcept>

namespace Quant
{
    namespace
    {
        std::string escapeCsv(const std::string& value)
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

        std::string boolToString(bool value)
        {
            return value ? "TRUE" : "FALSE";
        }
    }

    void CalibrationResultsExporter::exportToCsv(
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

        // Separator ; 
        file << "Instrument;"
            << "StartTenor;"
            << "MaturityTenor;"
            << "Index;"
            << "MarketQuote;"
            << "ModelQuote;"
            << "AbsoluteResidual;"
            << "RelativeResidual;"
            << "AbsoluteResidualTest;"
            << "absResidualTol;"
            << "RelativeResidualTest;"
            << "relativeResidualTol\n";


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
                << result.relativeResidualTol << ";"
                << "\n";
        }

        if (!file.good())
        {
            throw std::runtime_error(
                "Error while writing calibration results.");
        }

        file.close();
    }
}*/