#include <algorithm>
#include "PowerStation.hpp"

using std::shared_ptr;
using std::vector;
using std::chrono::nanoseconds;

using namespace DataParsing;

namespace DataModel
{
	const std::string_view PowerStation::SerializeKeyId = "id";
	const std::string_view PowerStation::SerializeKeyChargerIds = "chargerIds";

	struct TimeUp
	{
		nanoseconds start;
		nanoseconds end;
	};

	/// <summary>
	/// Calculates the up time of any Charger that the Power Station manages.
	/// </summary>
	/// <returns>The percent, as an integer, that the Station had a Charger up and running.</returns>
	uint32_t PowerStation::CalculateUpTimerPercent(vector<shared_ptr<ChargerLog>>& logs)
	{
		this->_logs = vector<shared_ptr<ChargerLog>>(logs);
		std::erase_if(
			this->_logs,
			[this](shared_ptr<ChargerLog> log)->bool
			{
				return std::find(_chargerIds.begin(), _chargerIds.end(), log->chargerId) == _chargerIds.end();
			}
		);
		std::sort(this->_logs.begin(), this->_logs.end());

		nanoseconds start = nanoseconds::max();
		nanoseconds end = nanoseconds::min();

		vector<TimeUp> upTime;

		for (auto chargerLog : this->_logs)
		{
			if (start > chargerLog->start) start = chargerLog->start;
			if (end < chargerLog->end) end = chargerLog->end;

			if (chargerLog->isUp)
			{
				if (upTime.size() == 0)
				{
					upTime.push_back({ chargerLog->start, chargerLog->end });
				}
				else
				{
					TimeUp& last = upTime.back();
					if (!(chargerLog->end < last.start || chargerLog->start > last.end))
					{
						last.end = last.end >= chargerLog->end ? last.end : chargerLog->end;
						last.start = last.start <= chargerLog->start ? last.start : chargerLog->start;
					}
					else
					{
						upTime.push_back({ chargerLog->start, chargerLog->end });
					}
				}
			}
		}

		nanoseconds denominator = end - start;
		nanoseconds numerator = nanoseconds(0);

		for (auto combinedLog : upTime)
		{
			numerator += combinedLog.end - combinedLog.start;
		}
		_upTimePercent = (numerator * 100) / denominator;
		return _upTimePercent;
	}

	uint32_t PowerStation::UpTimerPercent() { return _upTimePercent; }

	/// <summary>
	/// The Id of the Power Station.
	/// </summary>
	/// <returns>Station Id</returns>
	uint32_t PowerStation::Id()
	{
		return _id;
	}

	/// <summary>
	/// Function to read or write the PowerStation to a data stream.
	/// </summary>
	/// <param name="data">The location/formatter of the data that is being read/written.</param>
	/// <returns>Enum value that indications state of parsing.</returns>
	ParseError PowerStation::Serialize(BaseParser& data)
	{
		ParseError retState = data.Parse(PowerStation::SerializeKeyId, &_id);
		
		if (retState != ParseError::Ok) return retState;
		
		return data.Parse(PowerStation::SerializeKeyChargerIds, &_chargerIds);
		
	}


	bool PowerStation::ValidateChargerIds(std::vector<uint32_t> &usedChargerIds)
	{
		
		for (auto chargerId : _chargerIds)
		{			
			auto isInUse = std::find(usedChargerIds.begin(), usedChargerIds.end(), chargerId) != usedChargerIds.end();			
			if (isInUse) return false;
		}
		return true;
	}

	void PowerStation::AddChargerIdsToUseList(std::vector<uint32_t> &usedChargerIds)
	{
		usedChargerIds.insert(usedChargerIds.end(), _chargerIds.begin(), _chargerIds.end());
	}
}