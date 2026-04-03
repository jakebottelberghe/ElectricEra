#pragma once
#include "BaseParser.hpp"

#include <charger_lib/charger_lib.h>

namespace DataParsing
{
	class BaseParser;

	class CHARGER_LIB_EXPORT ISerializable {
	public:

		/// <summary>
		/// Function to read or write the PowerStation to a data stream.
		/// </summary>
		/// <param name="data">The location/formatter of the data that is being read/written.</param>
		/// <returns>Enum value that indications state of parsing.</returns>
		virtual ParseError Serialize(BaseParser& data) = 0;
	};
}