#include "main/leveldata/MonsterData.hpp"
#include "main/leveldata/LevelData.hpp"

inline dq6::level::MonsterData* dq6::level::MonsterData::getRecord(int index)
{
    return (MonsterData*)binary_.getRecord(index, addr_, filename_, loadSwitch_);
}

const char* dq6::level::MonsterData::filename_ = "data/leveldata/dq6ds_monster.dat";
ExcelBinaryData dq6::level::MonsterData::binary_;
void* dq6::level::MonsterData::addr_;
dss::File::LoadSwitch dq6::level::MonsterData::loadSwitch_;
char dq6::level::MonsterData::dataRegion[14456];

THUMB void dq6::level::MonsterData::setup()
{
    loadSwitch_ = (dss::File::LoadSwitch)levelData.getLoadType(21);
    binary_.setupHeader(filename_, loadSwitch_);
    addr_ = dataRegion;
    binary_.setup(sizeof(dataRegion));
    getRecord(0);
}
