#include "main/leveldata/PlayerData8.hpp"
#include "main/leveldata/LevelData.hpp"

const char* dq6::level::PlayerData8::filename_ = "data/leveldata/dq6ds_player_level8.dat";
ExcelBinaryData dq6::level::PlayerData8::binary_;
void* dq6::level::PlayerData8::addr_;
dss::File::LoadSwitch dq6::level::PlayerData8::loadSwitch_;
char dq6::level::PlayerData8::dataRegion[40];

THUMB void dq6::level::PlayerData8::setup()
{
    loadSwitch_ = (dss::File::LoadSwitch)levelData.getLoadType(58);
    binary_.setupHeader(filename_, loadSwitch_);
    addr_ = dataRegion;
    binary_.setup(sizeof(dataRegion));
}
