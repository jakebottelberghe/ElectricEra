#include <string>
#include <algorithm>
#include "TextParseReader.hpp"

using std::string;
using std::string_view;
using std::chrono::nanoseconds;
using std::shared_ptr;

using namespace DataParsing;

TextParseReader::TextParseReader(shared_ptr<TSVTokenizer> tokenizer)
	: tokenReaderSource(tokenizer), trackingVectorData(false), vectorName(""), vectorIndex(0)
{}

TSVTokenizerError TextParseReader::ReadStringFromSource(const std::string_view& name, std::string& out)
{
	TSVTokenizerError readError = TSVTokenizerError::Ok;
	if (trackingVectorData)
	{
		readError = tokenReaderSource->GetIndexedValue(name, vectorIndex, out);
		++vectorIndex;
	}
	else
	{
		readError = tokenReaderSource->GetValue(name, out);
	}
	return readError;
}

ParseError TextParseReader::ProcessUInt32(const string_view& name, uint32_t& value)
{
	string baseData;
	ParseError ret = ParseError::Ok;
	TSVTokenizerError readError = ReadStringFromSource(name, baseData);
	if (readError != TSVTokenizerError::Ok) {
		return ParseError::Failed;
	}

	try {
		value = std::stoul(baseData);
	}
	catch (const std::invalid_argument& ) {
		ret = ParseError::Failed_InvalidType;
	}
	catch (const std::out_of_range& ) {
		ret = ParseError::Failed_InvalidType;
	}

	return ret;
}

ParseError TextParseReader::ProcessNanoseconds(const string_view& name, nanoseconds& value)
{
	string baseData;
	ParseError ret = ParseError::Ok;
	long long baseValueForNano = 0;
	TSVTokenizerError readError = ReadStringFromSource(name, baseData);
	if (readError != TSVTokenizerError::Ok) return ParseError::Failed;

	try {
		baseValueForNano = std::stoll(baseData);
		value = nanoseconds(baseValueForNano);
	}
	catch (const std::invalid_argument& e) {
		ret = ParseError::Failed_InvalidType;
	}
	catch (const std::out_of_range& e) {
		ret = ParseError::Failed_InvalidType;
	}

	return ret;
}

ParseError TextParseReader::ProcessBool(const string_view& name, bool& value)
{
	string baseData;
	string tolower = "     ";
	TSVTokenizerError readError = ReadStringFromSource(name, baseData);
	if (readError != TSVTokenizerError::Ok) return ParseError::Failed;
	
	std::transform(baseData.begin(), baseData.end(), tolower.begin(), ::tolower);

	if (tolower == "true ")
	{
		value = true;
	}
	else if (tolower == "false")
	{
		value = false;
	}
	else
	{
		return ParseError::Failed_InvalidType;
	}

	return ParseError::Ok;
}

uint32_t TextParseReader::CheckSize(const string_view& name)
{
	TSVHeaderData header;
	auto headerError = tokenReaderSource->GetHeader(name, header);
	if (headerError != TSVTokenizerError::Ok)
	{
		return 0;
	}
	if (header.CountType == CellCount::UnboundedCell)
	{
		return header.EndCell - header.StartCell;
	}
	return 1;
}

ParseError TextParseReader::ParseStartVector(const string_view& name, uint32_t _size)
{
	trackingVectorData = true;
	vectorName = name;
	vectorIndex = 0;
	return ParseError::Ok;
}

ParseError TextParseReader::ParseEndVector(const string_view& name)
{
	if (name != vectorName) return ParseError::Failed;
	trackingVectorData = false;
	return ParseError::Ok;
}