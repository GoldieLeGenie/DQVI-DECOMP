#include "main/leveldata/PlayerData13.hpp"
#include "main/leveldata/LevelData.hpp"

const char* dq6::level::PlayerData13::filename_ = "data/leveldata/dq6ds_player_level13.dat";
ExcelBinaryData dq6::level::PlayerData13::binary_;
void* dq6::level::PlayerData13::addr_;
dss::File::LoadSwitch dq6::level::PlayerData13::loadSwitch_;
char dq6::level::PlayerData13::dataRegion[40];

THUMB void dq6::level::PlayerData13::setup()
{
    loadSwitch_ = (dss::File::LoadSwitch)levelData.getLoadType(63);
    binary_.setupHeader(filename_, loadSwitch_);
    addr_ = dataRegion;
    binary_.setup(sizeof(dataRegion));
}
