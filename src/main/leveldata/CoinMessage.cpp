#include "main/leveldata/CoinMessage.hpp"
#include "main/leveldata/LevelData.hpp"

const char* dq6::level::CoinMessage::filename_ = "data/leveldata/dq6ds_coin_message.dat";
ExcelBinaryData dq6::level::CoinMessage::binary_;
void* dq6::level::CoinMessage::addr_;
dss::File::LoadSwitch dq6::level::CoinMessage::loadSwitch_;
char dq6::level::CoinMessage::dataRegion[104];

THUMB void dq6::level::CoinMessage::setup()
{
    loadSwitch_ = (dss::File::LoadSwitch)levelData.getLoadType(128);
    binary_.setupHeader(filename_, loadSwitch_);
    addr_ = dataRegion;
    binary_.setup(sizeof(dataRegion));
    binary_.getRecord(0, addr_, filename_, loadSwitch_);
}

THUMB void dq6::level::CoinMessage::cleanup()
{
}
