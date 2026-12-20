#include "main/leveldata/CharacterWidth.hpp"
#include "main/leveldata/LevelData.hpp"

const char* dq6::level::CharacterWidth::filename_ = "data/leveldata/dq6ds_character_width.dat";
ExcelBinaryData dq6::level::CharacterWidth::binary_;
dss::File::LoadSwitch dq6::level::CharacterWidth::loadSwitch_;
void* dq6::level::CharacterWidth::addr_;

THUMB void dq6::level::CharacterWidth::setup()
{
    loadSwitch_ = (dss::File::LoadSwitch)levelData.getLoadType(26);
    binary_.setupHeader(filename_, loadSwitch_);
    addr_ = binary_.setup();
    binary_.getRecord(0, addr_, filename_, loadSwitch_);
}

THUMB void dq6::level::CharacterWidth::cleanup()
{
    binary_.cleanup(addr_);
}
