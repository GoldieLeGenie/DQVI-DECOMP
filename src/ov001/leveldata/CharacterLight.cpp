#include "ov001/leveldata/CharacterLight.hpp"
#include "main/leveldata/LevelData.hpp"

const char* dq6::level::CharacterLight::filename_ = "data/leveldata/dq6ds_chara_light.dat";
ExcelBinaryData dq6::level::CharacterLight::binary_;
dss::File::LoadSwitch dq6::level::CharacterLight::loadSwitch_;
void* dq6::level::CharacterLight::addr_;

THUMB void dq6::level::CharacterLight::setup()
{
    loadSwitch_ = (dss::File::LoadSwitch)levelData.getLoadType(28);
    binary_.setupHeader(filename_, loadSwitch_);
    addr_ = binary_.setup();
    binary_.getRecord(0, addr_, filename_, loadSwitch_);
}

THUMB void dq6::level::CharacterLight::cleanup()
{
    binary_.cleanup(addr_);
}
