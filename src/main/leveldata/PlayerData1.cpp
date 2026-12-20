#include "main/leveldata/PlayerData1.hpp"
#include "main/leveldata/LevelData.hpp"

const char* dq6::level::PlayerData1::filename_ = "data/leveldata/dq6ds_player_level1.dat";
ExcelBinaryData dq6::level::PlayerData1::binary_;
void* dq6::level::PlayerData1::addr_;
dss::File::LoadSwitch dq6::level::PlayerData1::loadSwitch_;
char dq6::level::PlayerData1::dataRegion[40];

THUMB void dq6::level::PlayerData1::setup()
{
    loadSwitch_ = (dss::File::LoadSwitch)levelData.getLoadType(51);
    binary_.setupHeader(filename_, loadSwitch_);
    addr_ = dataRegion;
    binary_.setup(sizeof(dataRegion));
}
