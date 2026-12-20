#include "main/leveldata/MedalMessage.hpp"
#include "main/leveldata/LevelData.hpp"

const char* dq6::level::MedalMessage::filename_ = "data/leveldata/dq6ds_medal_message.dat";
ExcelBinaryData dq6::level::MedalMessage::binary_;
void* dq6::level::MedalMessage::addr_;
dss::File::LoadSwitch dq6::level::MedalMessage::loadSwitch_;
char dq6::level::MedalMessage::dataRegion[136];

THUMB void dq6::level::MedalMessage::setup()
{
    loadSwitch_ = (dss::File::LoadSwitch)levelData.getLoadType(122);
    binary_.setupHeader(filename_, loadSwitch_);
    addr_ = dataRegion;
    binary_.setup(sizeof(dataRegion));
}

THUMB void dq6::level::MedalMessage::cleanup()
{
}
