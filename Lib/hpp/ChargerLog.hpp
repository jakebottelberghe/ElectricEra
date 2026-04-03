#pragma once

#include <chrono>
#include "ISerializable.hpp"

#include <charger_lib/charger_lib.h>

namespace DataModel
{
	class CHARGER_LIB_EXPORT ChargerLog : public DataParsing::ISerializable {
	public:
		std::chrono::nanoseconds start;
		std::chrono::nanoseconds end;
		bool isUp;
		uint32_t chargerId;

		auto operator <=> (const ChargerLog& right) const
		{
			auto idCompare = chargerId <=> right.chargerId;
			if (idCompare != 0)
			{
				return idCompare;
			}
			return start <=> right.start;

		};

		virtual DataParsing::ParseError Serialize(DataParsing::BaseParser& data);
	};
}