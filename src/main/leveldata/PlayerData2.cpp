#include "main/leveldata/PlayerData2.hpp"
#include "main/leveldata/LevelData.hpp"

const char* dq6::level::PlayerData2::filename_ = "data/leveldata/dq6ds_player_level2.dat";
ExcelBinaryData dq6::level::PlayerData2::binary_;
void* dq6::level::PlayerData2::addr_;
dss::File::LoadSwitch dq6::level::PlayerData2::loadSwitch_;
char dq6::level::PlayerData2::dataRegion[40];

THUMB void dq6::level::PlayerData2::setup()
{
    loadSwitch_ = (dss::File::LoadSwitch)levelData.getLoadType(52);
    binary_.setupHeader(filename_, loadSwitch_);
    addr_ = dataRegion;
    binary_.setup(sizeof(dataRegion));
}
