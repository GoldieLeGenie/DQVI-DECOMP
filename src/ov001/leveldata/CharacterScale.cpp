#include "ov001/leveldata/CharacterScale.hpp"
#include "main/leveldata/LevelData.hpp"

const char* dq6::level::CharacterScale::filename_ = "data/leveldata/dq6ds_character_scale.dat";
ExcelBinaryData dq6::level::CharacterScale::binary_;
void* dq6::level::CharacterScale::addr_;
dss::File::LoadSwitch dq6::level::CharacterScale::loadSwitch_;
char dq6::level::CharacterScale::dataRegion[0x400];

THUMB void dq6::level::CharacterScale::setup()
{
    loadSwitch_ = (dss::File::LoadSwitch)levelData.getLoadType(27);
    binary_.setupHeader(filename_, loadSwitch_);
    addr_ = dataRegion;
    binary_.setup(sizeof(dataRegion));
    binary_.getRecord(0, addr_, filename_, loadSwitch_);
}

THUMB void dq6::level::CharacterScale::cleanup()
{
}
