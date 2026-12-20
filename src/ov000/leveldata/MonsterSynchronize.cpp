#include "ov000/leveldata/MonsterSynchronize.hpp"
#include "main/leveldata/LevelData.hpp"

#pragma thumb on

inline dq6::level::MonsterSynchronize* dq6::level::MonsterSynchronize::getRecord(int index)
{
    return (MonsterSynchronize*)binary_.getRecord(index, addr_, filename_, loadSwitch_);
}

const char* dq6::level::MonsterSynchronize::filename_ = "data/leveldata/dq6ds_monster_synchronize.dat";
dss::File::LoadSwitch dq6::level::MonsterSynchronize::loadSwitch_;
void* dq6::level::MonsterSynchronize::addr_;
ExcelBinaryData dq6::level::MonsterSynchronize::binary_;
char dq6::level::MonsterSynchronize::container_[0x144];

void dq6::level::MonsterSynchronize::setup()
{
    loadSwitch_ = (dss::File::LoadSwitch)levelData.getLoadType(0x16);
    binary_.setupHeader(filename_, loadSwitch_);
    addr_ = container_;
    binary_.setup(sizeof(container_));
    getRecord(0);
}

void dq6::level::MonsterSynchronize::cleanup()
{
}
