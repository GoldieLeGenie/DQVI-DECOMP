#include "main/leveldata/PlayerData12.hpp"
#include "main/leveldata/LevelData.hpp"

const char* dq6::level::PlayerData12::filename_ = "data/leveldata/dq6ds_player_level12.dat";
ExcelBinaryData dq6::level::PlayerData12::binary_;
void* dq6::level::PlayerData12::addr_;
dss::File::LoadSwitch dq6::level::PlayerData12::loadSwitch_;
char dq6::level::PlayerData12::dataRegion[40];

THUMB void dq6::level::PlayerData12::setup()
{
    loadSwitch_ = (dss::File::LoadSwitch)levelData.getLoadType(62);
    binary_.setupHeader(filename_, loadSwitch_);
    addr_ = dataRegion;
    binary_.setup(sizeof(dataRegion));
}
