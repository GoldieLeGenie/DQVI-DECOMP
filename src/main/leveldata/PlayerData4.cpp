#include "main/leveldata/PlayerData4.hpp"
#include "main/leveldata/LevelData.hpp"

const char* dq6::level::PlayerData4::filename_ = "data/leveldata/dq6ds_player_level4.dat";
ExcelBinaryData dq6::level::PlayerData4::binary_;
void* dq6::level::PlayerData4::addr_;
dss::File::LoadSwitch dq6::level::PlayerData4::loadSwitch_;
char dq6::level::PlayerData4::dataRegion[40];

THUMB void dq6::level::PlayerData4::setup()
{
    loadSwitch_ = (dss::File::LoadSwitch)levelData.getLoadType(54);
    binary_.setupHeader(filename_, loadSwitch_);
    addr_ = dataRegion;
    binary_.setup(sizeof(dataRegion));
}
