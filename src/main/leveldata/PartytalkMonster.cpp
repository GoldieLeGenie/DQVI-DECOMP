#include "main/leveldata/PartytalkMonster.hpp"
#include "main/leveldata/LevelData.hpp"

const char* dq6::level::PartytalkMonster::filename_ = "data/leveldata/dq6ds_partytalk_monster.dat";
ExcelBinaryData dq6::level::PartytalkMonster::binary_;
dss::File::LoadSwitch dq6::level::PartytalkMonster::loadSwitch_;
void* dq6::level::PartytalkMonster::addr_;

THUMB void dq6::level::PartytalkMonster::setup()
{
    loadSwitch_ = (dss::File::LoadSwitch)levelData.getLoadType(230);
    binary_.setupHeader(filename_, loadSwitch_);
    addr_ = binary_.setup();
    binary_.getRecord(0, addr_, filename_, loadSwitch_);
}

THUMB void dq6::level::PartytalkMonster::cleanup()
{
    binary_.cleanup(addr_);
}
