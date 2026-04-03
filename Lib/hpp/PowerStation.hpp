#pragma once
#include <vector>
#include <memory>
#include <chrono>

#include "ParserEnum.hpp"
#include "BaseParser.hpp"
#include "ISerializable.hpp"
#include "ChargerLog.hpp"

#include <charger_lib/charger_lib.h>

namespace DataModel
{
	/// <summary>
	/// Power Station object that will be track over all up and down time of the chargers.
	/// </summary>
	class  CHARGER_LIB_EXPORT  PowerStation : public DataParsing::ISerializable {
	private:
	#ifdef TESTING
	public:
	#endif
		const static std::string_view SerializeKeyId;
		const static std::string_view SerializeKeyChargerIds;

		/// <summary>
		/// We are tracking the charger ids that are in this station.
		/// </summary>
		std::vector<uint32_t> _chargerIds;

		std::vector<std::shared_ptr<ChargerLog>> _logs;

		uint32_t _upTimePercent;

		uint32_t _id;

	public:

		/// <summary>
		/// Calculates the up time of any Charger that the Power Station manages.
		/// </summary>
		/// <returns>The percent, as an integer, that the Station had a Charger up and running.</returns>
		uint32_t CalculateUpTimerPercent(std::vector<std::shared_ptr<ChargerLog>>& logs);

		uint32_t UpTimerPercent();

		bool ValidateChargerIds(std::vector<uint32_t> &usedChargerIds);

		void AddChargerIdsToUseList(std::vector<uint32_t> &usedChargerIds);

		/// <summary>
		/// The Id of the Power Station.
		/// </summary>
		/// <returns>Station Id</returns>
		uint32_t Id();
		
		/// <summary>
		/// Handling the compare operators.
		/// </summary>
		/// <param name="right">The right hand object for the compare operator.</param>
		/// <returns>The correct out type for the compare operator.</returns>
		auto operator <=> (const PowerStation& right) const
		{
			return _id <=> right._id;
		}

		/// <summary>
		/// Function to read or write the PowerStation to a data stream.
		/// </summary>
		/// <param name="data">The location/formatter of the data that is being read/written.</param>
		/// <returns>Enum value that indications state of parsing.</returns>
		virtual DataParsing::ParseError Serialize(DataParsing::BaseParser& data);
	};
}