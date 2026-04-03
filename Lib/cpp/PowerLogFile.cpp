#include "PowerLogFile.hpp"
#include "PowerStation.hpp"
#include "ChargerLog.hpp"
#include "ParserEnum.hpp"

#include <fstream>
#include <algorithm>

using std::vector;
using std::string_view;
using std::shared_ptr;
using std::string;
using std::make_shared;
using std::ifstream;
using std::ostream;
using std::ios;

using namespace DataParsing;

namespace DataModel
{
	const string StationFileLine = "[Stations]";
	const string LogsFileLine = "[Charger Availability Reports]";

	enum class FileLocation
	{
		Unitialized,
		ReadingStation,
		ReadingLogs
	};

	ParseFileResponse PowerLogFile::ParseFile(string_view& filePath)
	{
		if (filePath.empty()) return ParseFileResponse::Error_Incorrect_Input;
		_powerStations.clear();
		_chargerLogs.clear();
		_powerStationUsedChargerIds.clear();

		string fp = string(filePath);

		ifstream file;
		file.open(fp, ios::in);

		if (!file.is_open()) return ParseFileResponse::Error_File_Does_Not_Exists;
		
		auto powerStationTokenizer = CreatePowerStationTokenizer();
		auto powerStationParser = CreateTextParser(powerStationTokenizer);

		auto logTokenizer = CreateChargerLogTokenizer();
		auto logParser = CreateTextParser(logTokenizer);

		auto readingFlag = FileLocation::Unitialized;
		ParseFileResponse returnStatus = ParseFileResponse::Ok;
		string line;

		while (file.good() && std::getline(file, line))
		{
			if (line.length() == 0) continue;

			if (line == StationFileLine)
			{
				readingFlag = FileLocation::ReadingStation;
				continue;
			}
			else if (line == LogsFileLine)
			{
				readingFlag = FileLocation::ReadingLogs;
				continue;
			}
			else if (readingFlag == FileLocation::Unitialized)
			{
				returnStatus = ParseFileResponse::Error_Parsing;
				break;
			}

			
			if (readingFlag == FileLocation::ReadingStation)
			{
				auto tokenizeStatus = powerStationTokenizer->TokenizeData(line);
				if (tokenizeStatus != TSVTokenizerError::Ok)
				{
					returnStatus = ParseFileResponse::Error_Parsing;
					break;
				}

				auto newStation = make_shared<PowerStation>();
				auto parsingStatus = newStation->Serialize(*powerStationParser);

				if (parsingStatus == ParseError::Ok)
				{
					if (!isPowerStationValid(newStation))
					{
						returnStatus = ParseFileResponse::Error_PowerStation_In_Use;
						break;
					}
					else
					{
						
						newStation->AddChargerIdsToUseList(_powerStationUsedChargerIds);
						_powerStations.push_back(newStation);
					}
					
				}
				else
				{
					returnStatus = ParseFileResponse::Error_Parsing;
					
					break;
				}
			}
			else if (readingFlag == FileLocation::ReadingLogs)
			{
				auto logTokenizeStatus = logTokenizer->TokenizeData(line);
				if (logTokenizeStatus != TSVTokenizerError::Ok)
				{
					returnStatus = ParseFileResponse::Error_Parsing;
					
					break;
				}

				auto newLog = make_shared<ChargerLog>();
				auto logParsingStatus = newLog->Serialize(*logParser);

				if (logParsingStatus == ParseError::Ok)
				{
					_chargerLogs.push_back(newLog);
				}
				else
				{
					returnStatus = ParseFileResponse::Error_Parsing;
					break;
				}
			}

		}

		file.close();
		return returnStatus;
	}
	
	void PowerLogFile::WritePowerStationPercent(ostream &out)
	{ 
		std::sort(
			_powerStations.begin(), 
			_powerStations.end(), 
			[](std::shared_ptr<PowerStation> left, std::shared_ptr<PowerStation> right) -> bool 
			{ 
				return *left < *right; 
			}
		);

		for (auto item : _powerStations)
		{
			out << item->Id() << " " << item->CalculateUpTimerPercent(_chargerLogs) << "\n";
		}
	}

	shared_ptr<TSVTokenizer> PowerLogFile::CreatePowerStationTokenizer()
	{
		TSVHeaderData itemId;
		itemId.Name = string("id");
		itemId.CountType = CellCount::OneCell;
		itemId.Type = CellType::Number;
		itemId.StartCell = 0;
		itemId.EndCell = 0;

		TSVHeaderData chargerIds;
		chargerIds.Name = string("chargerIds");
		chargerIds.CountType = CellCount::UnboundedCell;
		chargerIds.Type = CellType::Number;
		chargerIds.StartCell = 1;
		chargerIds.EndCell = 0;


		vector<TSVHeaderData> StationHeader = vector<TSVHeaderData>(2);

		StationHeader[0] = itemId;
		StationHeader[1] = chargerIds;

		return make_shared<DataParsing::TSVTokenizer>(' ', StationHeader);
	}

	shared_ptr<TSVTokenizer> PowerLogFile::CreateChargerLogTokenizer()
	{
		TSVHeaderData itemId;
		itemId.Name = string("id");
		itemId.CountType = CellCount::OneCell;
		itemId.Type = CellType::Number;
		itemId.StartCell = 0;
		itemId.EndCell = 0;

		TSVHeaderData startTime;
		startTime.Name = string("start");
		startTime.CountType = CellCount::OneCell;
		startTime.Type = CellType::Nanoseconds;
		startTime.StartCell = 1;
		startTime.EndCell = 0;

		TSVHeaderData endTime;
		endTime.Name = string("end");
		endTime.CountType = CellCount::OneCell;
		endTime.Type = CellType::Nanoseconds;
		endTime.StartCell = 2;
		endTime.EndCell = 0;

		TSVHeaderData isUp;
		isUp.Name = string("isUp");
		isUp.CountType = CellCount::OneCell;
		isUp.Type = CellType::Boolean;
		isUp.StartCell = 3;
		isUp.EndCell = 0;


		vector<TSVHeaderData> chargerLogHeader = vector<TSVHeaderData>(4);

		chargerLogHeader[0] = itemId;
		chargerLogHeader[1] = startTime;
		chargerLogHeader[2] = endTime;
		chargerLogHeader[3] = isUp;

		return make_shared<DataParsing::TSVTokenizer>(' ', chargerLogHeader);
	}

	shared_ptr<TextParseReader> PowerLogFile::CreateTextParser(shared_ptr<TSVTokenizer> tokenizer)
	{
		return make_shared<DataParsing::TextParseReader>(tokenizer);
	}

	bool PowerLogFile::isPowerStationValid(shared_ptr<PowerStation> &newStation)
	{
		if (_powerStations.end() == std::find_if(
			_powerStations.begin(),
			_powerStations.end(),
			[newStation](shared_ptr<PowerStation> station) -> bool { return newStation->Id() == station->Id(); }
			) 
		)
		{
			return newStation->ValidateChargerIds(_powerStationUsedChargerIds);
		}
		return false;
	}

}