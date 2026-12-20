#include "main/leveldata/MonsterAnim.hpp"
#include "main/leveldata/LevelData.hpp"

const char* dq6::level::MonsterAnim::filename_ = "data/leveldata/dq6ds_monster_anim.dat";
ExcelBinaryData dq6::level::MonsterAnim::binary_;
void* dq6::level::MonsterAnim::addr_;
dss::File::LoadSwitch dq6::level::MonsterAnim::loadSwitch_;
char dq6::level::MonsterAnim::dataRegion[280];

THUMB void dq6::level::MonsterAnim::setup()
{
    loadSwitch_ = (dss::File::LoadSwitch)levelData.getLoadType(20);
    binary_.setupHeader(filename_, loadSwitch_);
    addr_ = dataRegion;
    binary_.setup(sizeof(dataRegion));
}

THUMB void dq6::level::MonsterAnim::cleanup()
{
}
