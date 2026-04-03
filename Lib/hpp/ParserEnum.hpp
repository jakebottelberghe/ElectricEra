#pragma once

namespace DataParsing
{
	/// <summary>
	/// Enum for parsing states.
	/// </summary>
	enum class ParseError {
		Ok,
		Failed,
		Failed_InvalidType
	};

	enum class TSVTokenizerError {
		Ok,
		Failed,
		Failed_NotEnoughValues,
		Failed_ToManyValues,
		Failed_ToParse,
	};
}