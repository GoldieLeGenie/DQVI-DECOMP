#include "main/leveldata/KeyDataJH.hpp"
#include "main/leveldata/LevelData.hpp"

inline dq6::level::KeyDataJH* dq6::level::KeyDataJH::getRecord(int index)
{
    return (KeyDataJH*)binary_.getRecord(index, addr_, filename_, loadSwitch_);
}

const char* dq6::level::KeyDataJH::filename_ = "data/leveldata/dq6ds_keydata_jh.dat";
ExcelBinaryData dq6::level::KeyDataJH::binary_;
dss::File::LoadSwitch dq6::level::KeyDataJH::loadSwitch_;
void* dq6::level::KeyDataJH::addr_;

THUMB void dq6::level::KeyDataJH::setup()
{
    loadSwitch_ = (dss::File::LoadSwitch)levelData.getLoadType(190);
    binary_.setupHeader(filename_, loadSwitch_);
    addr_ = binary_.setup();
    getRecord(0);
}

THUMB void dq6::level::KeyDataJH::cleanup()
{
    binary_.cleanup(addr_);
}
