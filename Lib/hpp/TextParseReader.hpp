#pragma once
#include <string_view>
#include <chrono>
#include <memory>

#include "TSVTokenizer.hpp"
#include "BaseParser.hpp"
#include "ParserEnum.hpp"

#include <charger_lib/charger_lib.h>

namespace DataParsing
{
	class CHARGER_LIB_EXPORT TextParseReader : public BaseParser {
	private:
	#ifdef TESTING
	public:
	#endif
		std::shared_ptr<TSVTokenizer> tokenReaderSource;

		TSVTokenizerError ReadStringFromSource(const std::string_view& name, std::string& out);

		// TODO::Tracking internal state for parsing vectors and dictionaries need to be more robust.
		bool trackingVectorData;
		std::string vectorName;
		uint32_t vectorIndex;

	public:
		/// <summary>
		/// CTor for the Text Parse for reading data.
		/// </summary>
		/// <param name="tokenizer">The base text tokenizer for our project.</param>
		TextParseReader(std::shared_ptr<TSVTokenizer> tokenizer);

	public: // virtual functions from BaseParser class
		virtual ParseError ProcessUInt32(const std::string_view& name, uint32_t& value);
		virtual ParseError ProcessNanoseconds(const std::string_view& name, std::chrono::nanoseconds& value);
		virtual ParseError ProcessBool(const std::string_view& name, bool& value);

		virtual uint32_t CheckSize(const std::string_view& name);
		virtual ParseError ParseStartVector(const std::string_view& name, uint32_t size);
		virtual ParseError ParseEndVector(const std::string_view& name);
	};
}