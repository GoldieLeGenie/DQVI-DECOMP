#include "main/leveldata/CurlingLevelData.hpp"
#include "main/leveldata/LevelData.hpp"

inline dq6::level::CurlingMonster* dq6::level::CurlingMonster::getRecord(int index) { return (CurlingMonster*)binary_.getRecord(index, addr_, filename_, loadSwitch_); }

const char* dq6::level::CurlingMonster::filename_ = "data/leveldata/dq6ds_curling_monster.dat";
ExcelBinaryData dq6::level::CurlingMonster::binary_;
void* dq6::level::CurlingMonster::addr_;
dss::File::LoadSwitch dq6::level::CurlingMonster::loadSwitch_;
char dq6::level::CurlingMonster::dataRegion[sizeof(dataRegion)];

THUMB void dq6::level::CurlingMonster::setup()
{
    loadSwitch_ = (dss::File::LoadSwitch)levelData.getLoadType(0x67);
    binary_.setupHeader(filename_, loadSwitch_);
    addr_ = dataRegion;
    binary_.setup(sizeof(dataRegion));
    getRecord(0);
}
