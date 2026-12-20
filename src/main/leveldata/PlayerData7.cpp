#include "main/leveldata/PlayerData7.hpp"
#include "main/leveldata/LevelData.hpp"

const char* dq6::level::PlayerData7::filename_ = "data/leveldata/dq6ds_player_level7.dat";
ExcelBinaryData dq6::level::PlayerData7::binary_;
void* dq6::level::PlayerData7::addr_;
dss::File::LoadSwitch dq6::level::PlayerData7::loadSwitch_;
char dq6::level::PlayerData7::dataRegion[40];

THUMB void dq6::level::PlayerData7::setup()
{
    loadSwitch_ = (dss::File::LoadSwitch)levelData.getLoadType(57);
    binary_.setupHeader(filename_, loadSwitch_);
    addr_ = dataRegion;
    binary_.setup(sizeof(dataRegion));
}
