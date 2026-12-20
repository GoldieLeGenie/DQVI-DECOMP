#include "main/leveldata/PlayerData9.hpp"
#include "main/leveldata/LevelData.hpp"

const char* dq6::level::PlayerData9::filename_ = "data/leveldata/dq6ds_player_level9.dat";
ExcelBinaryData dq6::level::PlayerData9::binary_;
void* dq6::level::PlayerData9::addr_;
dss::File::LoadSwitch dq6::level::PlayerData9::loadSwitch_;
char dq6::level::PlayerData9::dataRegion[40];

THUMB void dq6::level::PlayerData9::setup()
{
    loadSwitch_ = (dss::File::LoadSwitch)levelData.getLoadType(59);
    binary_.setupHeader(filename_, loadSwitch_);
    addr_ = dataRegion;
    binary_.setup(sizeof(dataRegion));
}
