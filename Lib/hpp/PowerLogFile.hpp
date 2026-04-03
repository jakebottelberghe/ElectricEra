#pragma once

#include <vector>
#include <memory>
#include <ostream>
#include <string_view>

#include "ChargerLog.hpp"
#include "PowerStation.hpp"
#include "TSVTokenizer.hpp"
#include "TextParseReader.hpp"

#include <charger_lib/charger_lib.h>

namespace DataModel
{
	enum class ParseFileResponse
	{
		Ok = 0,
		Error_PowerStation_In_Use,
		Error_Parsing,
		Error_Incorrect_Input,
		Error_File_Does_Not_Exists

	};

	class CHARGER_LIB_EXPORT PowerLogFile
	{
	private:
	#ifdef TESTING
	public:
	#endif
		std::vector<std::shared_ptr<PowerStation>> _powerStations;
		std::vector<std::shared_ptr<ChargerLog>> _chargerLogs;
		std::vector<uint32_t> _powerStationUsedChargerIds;

		std::shared_ptr<DataParsing::TSVTokenizer> CreatePowerStationTokenizer();
		std::shared_ptr<DataParsing::TSVTokenizer> CreateChargerLogTokenizer();
		std::shared_ptr<DataParsing::TextParseReader> CreateTextParser(std::shared_ptr<DataParsing::TSVTokenizer> tokenizer);

		bool isPowerStationValid(std::shared_ptr<PowerStation>& isDuplicatePowerStation);

	public:

		ParseFileResponse ParseFile(std::string_view &filePath);
		void WritePowerStationPercent(std::ostream &output);
	};
}