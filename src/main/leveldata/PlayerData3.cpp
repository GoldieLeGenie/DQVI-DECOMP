#include "main/leveldata/PlayerData3.hpp"
#include "main/leveldata/LevelData.hpp"

const char* dq6::level::PlayerData3::filename_ = "data/leveldata/dq6ds_player_level3.dat";
ExcelBinaryData dq6::level::PlayerData3::binary_;
void* dq6::level::PlayerData3::addr_;
dss::File::LoadSwitch dq6::level::PlayerData3::loadSwitch_;
char dq6::level::PlayerData3::dataRegion[40];

THUMB void dq6::level::PlayerData3::setup()
{
    loadSwitch_ = (dss::File::LoadSwitch)levelData.getLoadType(53);
    binary_.setupHeader(filename_, loadSwitch_);
    addr_ = dataRegion;
    binary_.setup(sizeof(dataRegion));
}
