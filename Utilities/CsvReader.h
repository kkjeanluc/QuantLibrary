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
			double bid;
			double ask;

		};
			
		static std::vector<OISMarketData> readOIS(const std::string& path)
		{

			std::ifstream file(path);//C:/Users/kkjea/source/repos/QuantLibrary/Data/Market/EUR_ESTR_OIS_Market_Quotes.csv"); // Open the Market Data File
			if (!file.is_open())
			{
				std::runtime_error( "Can't open the file" + path);
			}

			std::vector<OISMarketData> oISMarketDatas; 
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

	};


}
