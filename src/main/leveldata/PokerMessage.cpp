#include "main/leveldata/PokerMessage.hpp"
#include "main/leveldata/LevelData.hpp"

const char* dq6::level::PokerMessage::filename_ = "data/leveldata/dq6ds_poker_message.dat";
ExcelBinaryData dq6::level::PokerMessage::binary_;
void* dq6::level::PokerMessage::addr_;
dss::File::LoadSwitch dq6::level::PokerMessage::loadSwitch_;
char dq6::level::PokerMessage::dataRegion[128];

THUMB void dq6::level::PokerMessage::setup()
{
    loadSwitch_ = (dss::File::LoadSwitch)levelData.getLoadType(132);
    binary_.setupHeader(filename_, loadSwitch_);
    addr_ = dataRegion;
    binary_.setup(sizeof(dataRegion));
    binary_.getRecord(0, addr_, filename_, loadSwitch_);
}

THUMB void dq6::level::PokerMessage::cleanup()
{
}
