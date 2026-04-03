#include <algorithm>

#include "TSVTokenizer.hpp"
using std::vector;
using std::string;
using std::string_view;

using namespace DataParsing;

TSVTokenizer::TSVTokenizer(char splitToken, std::vector<TSVHeaderData> headerData)
	: splitToken(splitToken), headerData(headerData)
{
}

TSVTokenizerError TSVTokenizer::TokenizeData(const string_view &data)
{
	tokenizedValues.clear();
	size_t start = 0;
	while (data.length() >= start) {
		size_t idx = data.find_first_of(splitToken, start);
		if (string_view::npos == idx) idx = data.length();
		tokenizedValues.push_back(data.substr(start, idx - start));
		start = idx + 1;
		while (start < data.length() && data[start] == splitToken) ++start;
	}
	if (tokenizedValues.size() < headerData.size()) return TSVTokenizerError::Failed_NotEnoughValues;

	size_t headerCount = 0;
	for (TSVHeaderData& tokenHeader : headerData) {
		
		if (tokenHeader.CountType == CellCount::UnboundedCell)
		{
			tokenHeader.EndCell = tokenizedValues.size();
			headerCount += tokenHeader.EndCell - tokenHeader.StartCell;
		}
		else
		{
			++headerCount;
		}
	}

	if (tokenizedValues.size() > headerCount) return TSVTokenizerError::Failed_ToManyValues;

	return TSVTokenizerError::Ok;
}

TSVTokenizerError TSVTokenizer::GetValue(const string_view &name, string &out)
{
	TSVHeaderData header;
	auto errorForHeader = GetHeader(name, header);

	if (errorForHeader != TSVTokenizerError::Ok) return errorForHeader;

	if (header.StartCell >= tokenizedValues.size())
	{
		return TSVTokenizerError::Failed;
	}

	out = tokenizedValues[header.StartCell];
	
	return TSVTokenizerError::Ok;
}

TSVTokenizerError TSVTokenizer::GetIndexedValue(const string_view& name, int idx, string& out)
{
	TSVHeaderData header;
	auto errorForHeader = GetHeader(name, header);

	if (errorForHeader != TSVTokenizerError::Ok) return errorForHeader;

	if (header.StartCell + idx >= tokenizedValues.size())
	{
		return TSVTokenizerError::Failed;
	}

	out = tokenizedValues[header.StartCell + idx];

	return TSVTokenizerError::Ok;
}

TSVTokenizerError TSVTokenizer::GetHeader(const std::string_view& name, TSVHeaderData& out)
{
	auto header = std::find_if(headerData.begin(), headerData.end(), [name](TSVHeaderData& item)->bool { return item.Name == name; });
	if (header == headerData.end())
	{
		return TSVTokenizerError::Failed;
	}
	out = *header;
	return TSVTokenizerError::Ok;
}