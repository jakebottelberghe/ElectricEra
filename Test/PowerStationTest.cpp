#include <gtest/gtest.h>
#include <vector>
#include <string>
#include <memory>
#include <chrono>
#include <tuple>

#include "TextParseReader.hpp"
#include "TSVTokenizer.hpp"
#include "TSVHeaderData.hpp"
#include "PowerStation.hpp"

using std::shared_ptr;
using std::make_shared;
using std::string;
using std::vector;
using std::tuple;
using std::get;
using std::chrono::nanoseconds;

using namespace DataParsing;
using namespace DataModel;

const std::string Id = "id";
const std::string ChargerIds = "chargerIds";

TEST(PowerLogFixture, Power_log_serialize)
{
    TSVHeaderData idItem;
    idItem.Name = Id;
    idItem.Type = CellType::Number;
    idItem.CountType = CellCount::OneCell;
    idItem.StartCell = 0;
    idItem.EndCell = -1;

    TSVHeaderData chargerItem;
    chargerItem.Name = ChargerIds;
    chargerItem.Type = CellType::Number;
    chargerItem.CountType = CellCount::UnboundedCell;
    chargerItem.StartCell = 1;
    chargerItem.EndCell = -1;

    string data = "001, 51, 0, 4852";
    shared_ptr<TSVTokenizer> tokenizer = make_shared<TSVTokenizer>(',', vector<TSVHeaderData>{idItem, chargerItem});
    tokenizer->TokenizeData(data);
    shared_ptr<TextParseReader> reader = make_shared<TextParseReader>(tokenizer);

    PowerStation station;
    auto error = station.Serialize(*reader);
    EXPECT_EQ(error, ParseError::Ok);
    EXPECT_EQ(station.Id(), 1);
    vector<uint32_t> chargeids = { 51, 0, 4852 };
    EXPECT_EQ(station._chargerIds, chargeids);
}

TEST(PowerLogFixture, Power_log_uptime)
{
    PowerStation station;
    station._chargerIds = { 51, 0 };
    auto charger51 = vector<tuple<uint32_t, uint32_t, bool>> { {500, 1000, false}, {1000, 1500, true} };
    auto charger0 = vector<tuple<uint32_t, uint32_t, bool>> { {250, 750, true}, {1250, 2250, false} };
    auto charger3 = vector<tuple<uint32_t, uint32_t, bool>> { {250, 2250, true} };

    vector<shared_ptr<ChargerLog>> chargerLogs;

    for(auto data : charger51)
    {
        auto newLog = make_shared<ChargerLog>();
        newLog->start = nanoseconds(get<0>(data));
        newLog->end = nanoseconds(get<1>(data));
        newLog->isUp = get<2>(data);
        newLog->chargerId = 51;
        chargerLogs.push_back(newLog);
    }

    for(auto data : charger0)
    {
        auto newLog = make_shared<ChargerLog>();
        newLog->start = nanoseconds(get<0>(data));
        newLog->end = nanoseconds(get<1>(data));
        newLog->isUp = get<2>(data);
        newLog->chargerId = 0;
        chargerLogs.push_back(newLog);
    }
    
    for(auto data : charger3)
    {
        auto newLog = make_shared<ChargerLog>();
        newLog->start = nanoseconds(get<0>(data));
        newLog->end = nanoseconds(get<1>(data));
        newLog->isUp = get<2>(data);
        newLog->chargerId = 3;
        chargerLogs.push_back(newLog);
    }
    auto timeup = station.CalculateUpTimerPercent(chargerLogs);
    EXPECT_EQ(timeup, 50);
}