#include <gtest/gtest.h>
#include <vector>
#include <string>
#include <memory>
#include <chrono>

#include "TextParseReader.hpp"
#include "TSVTokenizer.hpp"
#include "TSVHeaderData.hpp"

using namespace DataParsing;

using std::vector;
using std::string_view;
using std::shared_ptr;
using std::make_shared;
using std::string;
using std::chrono::nanoseconds;

class TextParserReaderFixture: public ::testing::Test
{
    protected:
    void SetUp() override 
    {        
        TSVHeaderData bItem;
        bItem.Name = bName;
        bItem.Type = CellType::Boolean;
        bItem.CountType = CellCount::OneCell;
        bItem.StartCell = 0;
        bItem.EndCell = -1;

        TSVHeaderData nuItem;
        nuItem.Name = nuName;
        nuItem.Type = CellType::Number;
        nuItem.CountType = CellCount::OneCell;
        nuItem.StartCell = 1;
        nuItem.EndCell = -1;
        
        TSVHeaderData naItem;
        naItem.Name = naName;
        naItem.Type = CellType::Nanoseconds;
        naItem.CountType = CellCount::OneCell;
        naItem.StartCell = 2;
        naItem.EndCell = -1;
        
        TSVHeaderData nuList;
        nuList.Name = nuListName;
        nuList.Type = CellType::Number;
        nuList.CountType = CellCount::UnboundedCell;
        nuList.StartCell = 3;
        nuList.EndCell = -1;
        vector<TSVHeaderData> headers = {bItem, nuItem, naItem, nuList};
        tokenizer = make_shared<TSVTokenizer>( token, headers );
        tokenizer->TokenizeData(data);

        reader = make_shared<TextParseReader>( tokenizer);
    }

    char token = ',';
    string data = "false, 10, 50000, 10, 20, 30, 40, 50";
    string bName = "bool";
    string nuName = "number";
    string naName = "nano";
    string nuListName = "numberList";
    nanoseconds actualNano = nanoseconds(50000);
    uint32_t listNumberData[5] = {10, 20, 30, 40, 50};

    shared_ptr<TSVTokenizer> tokenizer;
    shared_ptr<TextParseReader> reader;
};

TEST_F(TextParserReaderFixture, Validate_uint_parsing)
{
    uint32_t nvalue;
    auto error = reader->ProcessUInt32(nuName, nvalue);
    EXPECT_EQ(error, ParseError::Ok);
    EXPECT_EQ(nvalue, 10);
}

TEST_F(TextParserReaderFixture, Validate_bool_parsing)
{
    bool bvalue;
    auto error = reader->ProcessBool(bName, bvalue);
    EXPECT_EQ(error, ParseError::Ok);
    EXPECT_EQ(bvalue, false);
}

TEST_F(TextParserReaderFixture, Validate_nanosecond_parsing)
{
    nanoseconds nanoValue;
    auto error = reader->ProcessNanoseconds(naName, nanoValue);
    EXPECT_EQ(error, ParseError::Ok);
    EXPECT_EQ(nanoValue, actualNano);
}

TEST_F(TextParserReaderFixture, Validate_list_parsing)
{

    auto listSize = reader->CheckSize(nuListName);
    EXPECT_EQ(listSize, 5);

    auto startError = reader->ParseStartVector(nuListName, listSize);
    EXPECT_EQ(startError, ParseError::Ok);

    for(uint32_t i = 0; i < listSize; ++i)
    {
        uint32_t data = 0;
        auto parseError = reader->Parse(nuListName, &data);
        EXPECT_EQ(parseError, ParseError::Ok);
        EXPECT_EQ(data, listNumberData[i]);
    }

    auto endError = reader->ParseEndVector(nuListName);
    EXPECT_EQ(endError, ParseError::Ok);
}