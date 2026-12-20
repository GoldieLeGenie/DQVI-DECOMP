#include "main/leveldata/BattleMap.hpp"
#include "main/leveldata/LevelData.hpp"

inline dq6::level::BattleMap* dq6::level::BattleMap::getRecord(int index)
{
    return (BattleMap*)binary_.getRecord(index, addr_, filename_, loadSwitch_);
}

const char* dq6::level::BattleMap::filename_ = "data/leveldata/dq6ds_battle_map.dat";
ExcelBinaryData dq6::level::BattleMap::binary_;
void* dq6::level::BattleMap::addr_;
dss::File::LoadSwitch dq6::level::BattleMap::loadSwitch_;
char dq6::level::BattleMap::dataRegion[1640];

THUMB void dq6::level::BattleMap::setup()
{
    loadSwitch_ = (dss::File::LoadSwitch)levelData.getLoadType(40);
    binary_.setupHeader(filename_, loadSwitch_);
    addr_ = dataRegion;
    binary_.setup(sizeof(dataRegion));
    getRecord(0);
}
