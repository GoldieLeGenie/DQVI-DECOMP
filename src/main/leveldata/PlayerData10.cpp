#include "main/leveldata/PlayerData10.hpp"
#include "main/leveldata/LevelData.hpp"

const char* dq6::level::PlayerData10::filename_ = "data/leveldata/dq6ds_player_level10.dat";
ExcelBinaryData dq6::level::PlayerData10::binary_;
void* dq6::level::PlayerData10::addr_;
dss::File::LoadSwitch dq6::level::PlayerData10::loadSwitch_;
char dq6::level::PlayerData10::dataRegion[40];

THUMB void dq6::level::PlayerData10::setup()
{
    loadSwitch_ = (dss::File::LoadSwitch)levelData.getLoadType(60);
    binary_.setupHeader(filename_, loadSwitch_);
    addr_ = dataRegion;
    binary_.setup(sizeof(dataRegion));
}
