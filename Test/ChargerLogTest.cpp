#include <gtest/gtest.h>
#include <vector>
#include <string>
#include <memory>
#include <chrono>

#include "TextParseReader.hpp"
#include "TSVTokenizer.hpp"
#include "TSVHeaderData.hpp"
#include "ChargerLog.hpp"

using std::shared_ptr;
using std::make_shared;
using std::string;
using std::vector;
using std::chrono::nanoseconds;

using namespace DataParsing;
using namespace DataModel;

const static string SerializeIdChargerId = "id";
const static string SerializeIdStart = "start";
const static string SerializeIdEnd = "end";
const static string SerializeIdIsUpTime = "isUp";

TEST(ChangerLogFixture, Charger_log_serialize)
{
    TSVHeaderData idItem;
    idItem.Name = SerializeIdChargerId;
    idItem.Type = CellType::Number;
    idItem.CountType = CellCount::OneCell;
    idItem.StartCell = 0;
    idItem.EndCell = -1;

    TSVHeaderData startItem;
    startItem.Name = SerializeIdStart;
    startItem.Type = CellType::Nanoseconds;
    startItem.CountType = CellCount::OneCell;
    startItem.StartCell = 1;
    startItem.EndCell = -1;
    
    TSVHeaderData endItem;
    endItem.Name = SerializeIdEnd;
    endItem.Type = CellType::Nanoseconds;
    endItem.CountType = CellCount::OneCell;
    endItem.StartCell = 2;
    endItem.EndCell = -1;
    
    TSVHeaderData isUpItem;
    isUpItem.Name = SerializeIdIsUpTime;
    isUpItem.Type = CellType::Boolean;
    isUpItem.CountType = CellCount::OneCell;
    isUpItem.StartCell = 3;
    isUpItem.EndCell = -1;

    auto data = "1,5000,55000,true";
    shared_ptr<TSVTokenizer> tokenizer = make_shared<TSVTokenizer>(',', vector<TSVHeaderData>{idItem, startItem, endItem, isUpItem});
    tokenizer->TokenizeData(data);
    shared_ptr<TextParseReader> reader = make_shared<TextParseReader>(tokenizer);

    ChargerLog log;
    auto error = log.Serialize(*reader);
    EXPECT_EQ(error, ParseError::Ok);
    EXPECT_EQ(log.chargerId, 1);
    EXPECT_EQ(log.isUp, true);
    EXPECT_EQ(log.start, nanoseconds(5000));
    EXPECT_EQ(log.end, nanoseconds(55000));
    
}