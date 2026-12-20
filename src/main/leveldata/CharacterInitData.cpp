#include "main/leveldata/CharacterInitData.hpp"
#include "main/leveldata/LevelData.hpp"

inline dq6::level::CharacterInitData* dq6::level::CharacterInitData::getRecord(int index)
{
    return (CharacterInitData*)binary_.getRecord(index, addr_, filename_, loadSwitch_);
}

const char* dq6::level::CharacterInitData::filename_ = "data/leveldata/dq6ds_character_init.dat";
ExcelBinaryData dq6::level::CharacterInitData::binary_;
void* dq6::level::CharacterInitData::addr_;
dss::File::LoadSwitch dq6::level::CharacterInitData::loadSwitch_;
char dq6::level::CharacterInitData::dataRegion[3240];

THUMB void dq6::level::CharacterInitData::setup()
{
    loadSwitch_ = (dss::File::LoadSwitch)levelData.getLoadType(50);
    binary_.setupHeader(filename_, loadSwitch_);
    addr_ = dataRegion;
    binary_.setup(sizeof(dataRegion));
    getRecord(0);
}
