#include "ov000/leveldata/MonsterTransform.hpp"
#include "main/leveldata/LevelData.hpp"

#pragma thumb on

inline dq6::level::MonsterTransform* dq6::level::MonsterTransform::getRecord(int index)
{
    return (MonsterTransform*)binary_.getRecord(index, addr_, filename_, loadSwitch_);
}

const char* dq6::level::MonsterTransform::filename_ = "data/leveldata/dq6ds_monster_transform.dat";
dss::File::LoadSwitch dq6::level::MonsterTransform::loadSwitch_;
void* dq6::level::MonsterTransform::addr_;
ExcelBinaryData dq6::level::MonsterTransform::binary_;
char dq6::level::MonsterTransform::container_[0x50];

void dq6::level::MonsterTransform::setup()
{
    loadSwitch_ = (dss::File::LoadSwitch)levelData.getLoadType(0x17);
    binary_.setupHeader(filename_, loadSwitch_);
    addr_ = container_;
    binary_.setup(sizeof(container_));
    getRecord(0);
}

void dq6::level::MonsterTransform::cleanup()
{
}
