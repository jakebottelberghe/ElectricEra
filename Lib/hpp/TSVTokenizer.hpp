#pragma once
#include <vector>
#include <string>
#include <string_view>
#include <memory>

#include "TSVHeaderData.hpp"
#include "ParserEnum.hpp"

#include <charger_lib/charger_lib.h>

namespace DataParsing
{
	/// <summary>
	/// CSV Row Tokenizer. 
	/// Can take a given string and parse it into a list of tokens.
	/// Note: Tokenizer classes should inherit from a tokenizer interface but that is not needed for this 
	///			demo so we are forgoing this effort. 
	/// </summary>
	class CHARGER_LIB_EXPORT TSVTokenizer {
	private:
	#ifdef TESTING
	public:
	#endif
		char splitToken;
		std::vector<TSVHeaderData> headerData;
		std::vector<std::string_view> tokenizedValues;

	public:
		TSVTokenizer(char splitToken, std::vector<TSVHeaderData> headerData);

		TSVTokenizerError TokenizeData(const std::string_view& inputData);
		TSVTokenizerError GetValue(const std::string_view& name, std::string& out);
		TSVTokenizerError GetIndexedValue(const std::string_view& name, int idx, std::string& out);

		TSVTokenizerError GetHeader(const std::string_view& name, TSVHeaderData& out);
	};
}