#pragma once
#include <string>
#include <stdexcept>
#include <fstream>
#include <iostream>
#include <sstream>
#include<vector>
namespace Quant
{

	class CsvReader

	{
	public:
		struct OISMarketData
		{
			std::string tenor;
			double bid{};
			double ask{};

		};

		struct IBORMarketData
		{
			double bid{};
			double ask{};
			std::string fixedFrequency;
			std::string floatingFrequency;
			std::string maturityTenor;
			std::string startTenor;
			QuoteType typeQuote;
		};

	
		static std::vector<OISMarketData> readOIS(const std::string& path)
		{

			std::ifstream file(path);//C:/Users/kkjea/source/repos/QuantLibrary/Data/Market/EUR_ESTR_OIS_Market_Quotes.csv"); // Open the Market Data File
			if (!file.is_open())
			{
				throw std::runtime_error("Cannot open the file" + path);
			}

			std::vector<OISMarketData> oISMarketDatas{};
			std::string line;

			// Ignorer la 1re ligne (en-têtes)
			std::getline(file, line);

			while (std::getline(file, line)) {
				std::stringstream ss(line);
				std::string cellule;
				OISMarketData oIS;

				std::getline(ss, oIS.tenor, ';');          // Colonne 1 : texte
				std::getline(ss, cellule, ';');
				oIS.bid = std::stod(cellule);            // Colonne 2 : conversion en double
				std::getline(ss, cellule, ';');
				oIS.ask = std::stod(cellule);           // Colonne 3 : conversion en double


				oISMarketDatas.push_back(oIS);
			}
			return oISMarketDatas;
		};

			
		static std::vector<IBORMarketData> readIBOR(const std::string& path)
		{

			std::ifstream file(path);//C:/Users/kkjea/source/repos/QuantLibrary/Data/Market/EUR_ESTR_OIS_Market_Quotes.csv"); // Open the Market Data File
			if (!file.is_open())
			{
				throw std::runtime_error("Cannot open the file" + path);
			}

			std::vector<IBORMarketData> iBORMarketDatas{};
			std::string line;

			// Ignorer la 1re ligne (en-têtes)			

			std::getline(file, line);
	

			while (std::getline(file, line)) {
				std::stringstream ss(line);
				std::string typeQuote;
				std::string cell;
				IBORMarketData iBORdata;
				std::getline(ss, typeQuote, ';');

				if (typeQuote=="Deposit")
				{
					std::getline(ss, cell, ';');          // Colonne 2 : Instrument 
					std::getline(ss, cell, ';');// Colonne 3 : StartTenor
					iBORdata.startTenor = cell;
					std::getline(ss, cell, ';');          // Colonne 4 : MaturityTenor
					iBORdata.maturityTenor = cell;
					std::getline(ss, cell, ';');// Colonne 5 : Bid(%)
					iBORdata.bid = std::stod(cell);
					std::getline(ss, cell, ';');          // Colonne 6 : Ask(%)
					iBORdata.ask = std::stod(cell);
					iBORdata.fixedFrequency = "NA";
					iBORdata.floatingFrequency = "NA";
					iBORdata.typeQuote = QuoteType::Deposit;


				}
				else if (typeQuote == "FRA")
				{
					std::getline(ss, cell, ';');          // Colonne 2 : Instrument 
					std::getline(ss, cell, ';');// Colonne 3 : StartTenor
					iBORdata.startTenor = cell;
					std::getline(ss, cell, ';');          // Colonne 4 : MaturityTenor
					iBORdata.maturityTenor = cell;
					std::getline(ss, cell, ';');// Colonne 5 : Bid(%)
					iBORdata.bid = std::stod(cell);
					std::getline(ss, cell, ';');          // Colonne 6 : Ask(%)
					iBORdata.ask = std::stod(cell);
					iBORdata.fixedFrequency = "NA";
					iBORdata.floatingFrequency = "NA";
					
					iBORdata.typeQuote = QuoteType::FRA;


				}
				else if (typeQuote == "IRS")
				{
					std::getline(ss, cell, ';');          // Colonne 2 : Instrument 
					std::getline(ss, cell, ';');// Colonne 3 : StartTenor
					iBORdata.startTenor = cell;
					std::getline(ss, cell, ';');          // Colonne 4 : MaturityTenor
					iBORdata.maturityTenor = cell;
					std::getline(ss, cell, ';');// Colonne 5 : Bid(%)
					iBORdata.bid = std::stod(cell);
					std::getline(ss, cell, ';');          // Colonne 6 : Ask(%)
					iBORdata.ask = std::stod(cell);
					std::getline(ss, cell, ';');// Colonne 7 : Index
					std::getline(ss, cell, ';');          // Colonne 8 : FixedFrequency
					iBORdata.fixedFrequency = cell;
					std::getline(ss, cell, ';');// Colonne 9 : FloatingFrequency
					iBORdata.floatingFrequency = cell;
					iBORdata.typeQuote = QuoteType::Swap;


				}
				else
				{
					throw std::invalid_argument("Unknown quote type: " + typeQuote);
				}

					iBORMarketDatas.push_back(iBORdata);
			}
			return iBORMarketDatas;
		};

	};


}
