#include "main/leveldata/PlayerData5.hpp"
#include "main/leveldata/LevelData.hpp"

const char* dq6::level::PlayerData5::filename_ = "data/leveldata/dq6ds_player_level5.dat";
ExcelBinaryData dq6::level::PlayerData5::binary_;
void* dq6::level::PlayerData5::addr_;
dss::File::LoadSwitch dq6::level::PlayerData5::loadSwitch_;
char dq6::level::PlayerData5::dataRegion[40];

THUMB void dq6::level::PlayerData5::setup()
{
    loadSwitch_ = (dss::File::LoadSwitch)levelData.getLoadType(55);
    binary_.setupHeader(filename_, loadSwitch_);
    addr_ = dataRegion;
    binary_.setup(sizeof(dataRegion));
}
