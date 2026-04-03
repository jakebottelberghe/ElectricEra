#pragma once

#include <string_view>
#include <chrono>
#include <memory>
#include <vector>

#include "ISerializable.hpp"
#include "ParserEnum.hpp"

#include <charger_lib/charger_lib.h>

namespace DataParsing
{
	class ISerializable;
	class CHARGER_LIB_EXPORT BaseParser {
	
	public: // CTOR/DTOR
		virtual ~BaseParser() {};

	public: // Interface functions for the emplementation class.
		virtual ParseError ProcessUInt32(const std::string_view& name, uint32_t& value) = 0;
		virtual ParseError ProcessNanoseconds(const std::string_view& name, std::chrono::nanoseconds& value) = 0;
		virtual ParseError ProcessBool(const std::string_view& name, bool& value) = 0;

		virtual uint32_t CheckSize(const std::string_view& name) = 0;
		virtual ParseError ParseStartVector(const std::string_view& name, uint32_t size) = 0;
		virtual ParseError ParseEndVector(const std::string_view& name) = 0;

	public: // Implemented templates for data parsing
		template<typename parseType>
		ParseError Parse(const std::string_view& dataName, parseType* data)
		{
			// Verifying that the data type inherits from ISerializable.
			if (dynamic_cast<ISerializable*>(data) != nullptr)
			{
				return data->Serialize(this);
			}
			return ParseError::Failed_InvalidType;
		}
		
		template<typename parseType>
		ParseError Parse(const std::string_view& dataName, std::vector<parseType>* data)
		{
			const uint32_t size = CheckSize(dataName);
			ParseError error = ParseError::Ok;
			data->resize(size);
			ParseStartVector(dataName, size);
			for (uint32_t i = 0; i < size && error == ParseError::Ok; ++i)
			{
				error = Parse(dataName, &(*data)[i]);
				if (error != ParseError::Ok) return error;
			}
			ParseEndVector(dataName);
			return error;
		}
	};

	template<>
	inline ParseError BaseParser::Parse(const std::string_view& dataName, uint32_t* data) {
		return ProcessUInt32(dataName, *data);
	}

	template<>
	inline ParseError BaseParser::Parse(const std::string_view& dataName, std::chrono::nanoseconds* data) {
		return ProcessNanoseconds(dataName, *data);
	}

	template<>
	inline ParseError BaseParser::Parse(const std::string_view& dataName, bool* data) {
		return ProcessBool(dataName, *data);
	}
}