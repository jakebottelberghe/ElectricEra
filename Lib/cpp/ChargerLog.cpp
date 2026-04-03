#include <string_view>
#include "ChargerLog.hpp"

using std::chrono::nanoseconds;
using std::string_view;

using namespace DataParsing;

const static string_view SerializeIdChargerId = "id";
const static string_view SerializeIdStart = "start";
const static string_view SerializeIdEnd = "end";
const static string_view SerializeIdIsUpTime = "isUp";

namespace DataModel
{
	ParseError ChargerLog::Serialize(BaseParser& data)
	{
		ParseError parseError = data.Parse(SerializeIdChargerId, &chargerId);
		if (parseError != ParseError::Ok) return parseError;

		parseError = data.Parse(SerializeIdStart, &start);
		if (parseError != ParseError::Ok) return parseError;

		parseError = data.Parse(SerializeIdEnd, &end);
		if (parseError != ParseError::Ok) return parseError;

		return data.Parse(SerializeIdIsUpTime, &isUp);
	}
}