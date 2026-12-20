#include "main/leveldata/FukuroArmor.hpp"
#include "main/leveldata/LevelData.hpp"

inline dq6::level::FukuroArmor* dq6::level::FukuroArmor::getRecord(int index)
{
    return (FukuroArmor*)binary_.getRecord(index, addr_, filename_, loadSwitch_);
}

const char* dq6::level::FukuroArmor::filename_ = "data/leveldata/dq6ds_fukuro_armor.dat";
ExcelBinaryData dq6::level::FukuroArmor::binary_;
dss::File::LoadSwitch dq6::level::FukuroArmor::loadSwitch_;
void* dq6::level::FukuroArmor::addr_;

THUMB void dq6::level::FukuroArmor::setup()
{
    loadSwitch_ = (dss::File::LoadSwitch)levelData.getLoadType(212);
    binary_.setupHeader(filename_, loadSwitch_);
    addr_ = binary_.setup();
    getRecord(0);
}

THUMB void dq6::level::FukuroArmor::cleanup()
{
    binary_.cleanup(addr_);
}
