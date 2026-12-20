#include "main/leveldata/PlayerData16.hpp"
#include "main/leveldata/LevelData.hpp"

const char* dq6::level::PlayerData16::filename_ = "data/leveldata/dq6ds_player_level16.dat";
ExcelBinaryData dq6::level::PlayerData16::binary_;
void* dq6::level::PlayerData16::addr_;
dss::File::LoadSwitch dq6::level::PlayerData16::loadSwitch_;
char dq6::level::PlayerData16::dataRegion[40];

THUMB void dq6::level::PlayerData16::setup()
{
    loadSwitch_ = (dss::File::LoadSwitch)levelData.getLoadType(66);
    binary_.setupHeader(filename_, loadSwitch_);
    addr_ = dataRegion;
    binary_.setup(sizeof(dataRegion));
}
