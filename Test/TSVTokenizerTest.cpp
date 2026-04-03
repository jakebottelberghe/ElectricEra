#include <gtest/gtest.h>
#include <vector>
#include <string>

#include "TSVTokenizer.hpp"
#include "TSVHeaderData.hpp"

using namespace DataParsing;

using std::vector;
using std::string;

TEST(TSVTokenizerFixture, Initialization)
{
    TSVHeaderData item;
    item.Name = "Hello";
    item.Type = CellType::Boolean;
    item.CountType = CellCount::OneCell;
    item.StartCell = 0;
    item.EndCell = -1;

    vector<TSVHeaderData> headers;
    headers.push_back(item);
    char token = ',';

    TSVTokenizer tokenizer(token, headers);
    EXPECT_EQ(tokenizer.splitToken, token);
    EXPECT_EQ(tokenizer.headerData.size(), headers.size());

    EXPECT_EQ(tokenizer.headerData[0].Name,      headers[0].Name);
    EXPECT_EQ(tokenizer.headerData[0].Type,  headers[0].Type);
    EXPECT_EQ(tokenizer.headerData[0].CountType, headers[0].CountType);
    EXPECT_EQ(tokenizer.headerData[0].StartCell, headers[0].StartCell);
    EXPECT_EQ(tokenizer.headerData[0].EndCell,   headers[0].EndCell);
}

TEST(TSVTokenizerFixture, Tokenize_string_success)
{
    TSVHeaderData item;
    string bName = "bool";
    item.Name = bName;
    item.Type = CellType::Boolean;
    item.CountType = CellCount::OneCell;
    item.StartCell = 0;
    item.EndCell = 0;

    TSVHeaderData item2;
    string nName = "number";
    item2.Name = nName;
    item2.Type = CellType::Number;
    item2.CountType = CellCount::OneCell;
    item2.StartCell = 1;
    item2.EndCell = 0;

    vector<TSVHeaderData> headers = {item, item2};
    char token = ',';
    TSVTokenizer tokenizer(token, headers);
    
    auto tokCode = tokenizer.TokenizeData("false,10");
        
    string output;
    auto boolCode = tokenizer.GetValue(bName, output);

    string number;
    auto numberCode = tokenizer.GetValue(nName, number);
    EXPECT_EQ(tokCode, TSVTokenizerError::Ok);
    EXPECT_EQ(boolCode, TSVTokenizerError::Ok);
    EXPECT_EQ(numberCode, TSVTokenizerError::Ok);
    EXPECT_EQ(output, "false");
    EXPECT_EQ(number, "10");
}

TEST(TSVTokenizerFixture, Tokenize_string_fail_because_of_little_data)
{
    TSVHeaderData item;
    string bName = "bool";
    item.Name = bName;
    item.Type = CellType::Boolean;
    item.CountType = CellCount::OneCell;
    item.StartCell = 0;
    item.EndCell = 0;

    TSVHeaderData item2;
    string nName = "number";
    item2.Name = nName;
    item2.Type = CellType::Number;
    item2.CountType = CellCount::OneCell;
    item2.StartCell = 1;
    item2.EndCell = 0;

    vector<TSVHeaderData> headers = {item, item2};
    char token = ',';
    TSVTokenizer tokenizer(token, headers);
    
    auto tokCode = tokenizer.TokenizeData("false");
    EXPECT_EQ(tokCode, TSVTokenizerError::Failed_NotEnoughValues);
}

TEST(TSVTokenizerFixture, Tokenize_string_fail_because_to_much_data)
{
    TSVHeaderData item;
    string bName = "bool";
    item.Name = bName;
    item.Type = CellType::Boolean;
    item.CountType = CellCount::OneCell;
    item.StartCell = 0;
    item.EndCell = 0;

    TSVHeaderData item2;
    string nName = "number";
    item2.Name = nName;
    item2.Type = CellType::Number;
    item2.CountType = CellCount::OneCell;
    item2.StartCell = 1;
    item2.EndCell = 0;

    vector<TSVHeaderData> headers = {item, item2};
    char token = ',';
    TSVTokenizer tokenizer(token, headers);
    
    auto tokCode = tokenizer.TokenizeData("false,10,bob");
    EXPECT_EQ(tokCode, TSVTokenizerError::Failed_ToManyValues);
}

TEST(TSVTokenizerFixture, Tokenize_string_with_list_data)
{
    TSVHeaderData item;
    string bName = "bool";
    item.Name = bName;
    item.Type = CellType::Boolean;
    item.CountType = CellCount::OneCell;
    item.StartCell = 0;
    item.EndCell = 0;

    TSVHeaderData item2;
    string nName = "number";
    item2.Name = nName;
    item2.Type = CellType::Number;
    item2.CountType = CellCount::UnboundedCell;
    item2.StartCell = 1;
    item2.EndCell = 0;

    vector<TSVHeaderData> headers = {item, item2};
    char token = ',';
    TSVTokenizer tokenizer(token, headers);
    
    auto tokCode = tokenizer.TokenizeData("false,10,15,20");
    EXPECT_EQ(tokCode, TSVTokenizerError::Ok);
    TSVHeaderData numberHeader;
    auto headerCode = tokenizer.GetHeader(nName, numberHeader);
    EXPECT_EQ(headerCode, TSVTokenizerError::Ok);
    EXPECT_EQ(numberHeader.StartCell, 1);
    EXPECT_EQ(numberHeader.EndCell, 4);
}