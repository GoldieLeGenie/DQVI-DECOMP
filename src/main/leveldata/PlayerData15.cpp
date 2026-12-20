#include "main/leveldata/PlayerData15.hpp"
#include "main/leveldata/LevelData.hpp"

const char* dq6::level::PlayerData15::filename_ = "data/leveldata/dq6ds_player_level15.dat";
ExcelBinaryData dq6::level::PlayerData15::binary_;
void* dq6::level::PlayerData15::addr_;
dss::File::LoadSwitch dq6::level::PlayerData15::loadSwitch_;
char dq6::level::PlayerData15::dataRegion[40];

THUMB void dq6::level::PlayerData15::setup()
{
    loadSwitch_ = (dss::File::LoadSwitch)levelData.getLoadType(65);
    binary_.setupHeader(filename_, loadSwitch_);
    addr_ = dataRegion;
    binary_.setup(sizeof(dataRegion));
}
