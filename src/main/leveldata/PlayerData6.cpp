#include "main/leveldata/PlayerData6.hpp"
#include "main/leveldata/LevelData.hpp"

const char* dq6::level::PlayerData6::filename_ = "data/leveldata/dq6ds_player_level6.dat";
ExcelBinaryData dq6::level::PlayerData6::binary_;
void* dq6::level::PlayerData6::addr_;
dss::File::LoadSwitch dq6::level::PlayerData6::loadSwitch_;
char dq6::level::PlayerData6::dataRegion[40];

THUMB void dq6::level::PlayerData6::setup()
{
    loadSwitch_ = (dss::File::LoadSwitch)levelData.getLoadType(56);
    binary_.setupHeader(filename_, loadSwitch_);
    addr_ = dataRegion;
    binary_.setup(sizeof(dataRegion));
}
