#pragma once
#include <string>

#include <charger_lib/charger_lib.h>

namespace DataParsing
{
	enum class CellCount {
		OneCell,
		UnboundedCell
	};

	enum class CellType {
		Number,
		Nanoseconds,
		Boolean
	};

	struct CHARGER_LIB_EXPORT TSVHeaderData {
		std::string Name = "";
		CellCount CountType = CellCount::OneCell;
		CellType Type = CellType::Number;
		size_t StartCell = 0;
		size_t EndCell = 0;
		
		TSVHeaderData() = default;
		TSVHeaderData(const TSVHeaderData&) = default;
		bool operator == (const TSVHeaderData&) const = default;
	};
}