#include "main/leveldata/PlayerData11.hpp"
#include "main/leveldata/LevelData.hpp"

const char* dq6::level::PlayerData11::filename_ = "data/leveldata/dq6ds_player_level11.dat";
ExcelBinaryData dq6::level::PlayerData11::binary_;
void* dq6::level::PlayerData11::addr_;
dss::File::LoadSwitch dq6::level::PlayerData11::loadSwitch_;
char dq6::level::PlayerData11::dataRegion[40];

THUMB void dq6::level::PlayerData11::setup()
{
    loadSwitch_ = (dss::File::LoadSwitch)levelData.getLoadType(61);
    binary_.setupHeader(filename_, loadSwitch_);
    addr_ = dataRegion;
    binary_.setup(sizeof(dataRegion));
}
