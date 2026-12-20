#include "main/leveldata/KeyTableJH.hpp"
#include "main/leveldata/LevelData.hpp"

inline dq6::level::KeyTableJH* dq6::level::KeyTableJH::getRecord(int index)
{
    return (KeyTableJH*)binary_.getRecord(index, addr_, filename_, loadSwitch_);
}

const char* dq6::level::KeyTableJH::filename_ = "data/leveldata/dq6ds_keytable_jh.dat";
ExcelBinaryData dq6::level::KeyTableJH::binary_;
dss::File::LoadSwitch dq6::level::KeyTableJH::loadSwitch_;
void* dq6::level::KeyTableJH::addr_;

THUMB void dq6::level::KeyTableJH::setup()
{
    loadSwitch_ = (dss::File::LoadSwitch)levelData.getLoadType(192);
    binary_.setupHeader(filename_, loadSwitch_);
    addr_ = binary_.setup();
    getRecord(0);
}

THUMB void dq6::level::KeyTableJH::cleanup()
{
    binary_.cleanup(addr_);
}
