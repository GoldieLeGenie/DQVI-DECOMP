#include "main/leveldata/PlayerData14.hpp"
#include "main/leveldata/LevelData.hpp"

const char* dq6::level::PlayerData14::filename_ = "data/leveldata/dq6ds_player_level14.dat";
ExcelBinaryData dq6::level::PlayerData14::binary_;
void* dq6::level::PlayerData14::addr_;
dss::File::LoadSwitch dq6::level::PlayerData14::loadSwitch_;
char dq6::level::PlayerData14::dataRegion[40];

THUMB void dq6::level::PlayerData14::setup()
{
    loadSwitch_ = (dss::File::LoadSwitch)levelData.getLoadType(64);
    binary_.setupHeader(filename_, loadSwitch_);
    addr_ = dataRegion;
    binary_.setup(sizeof(dataRegion));
}
