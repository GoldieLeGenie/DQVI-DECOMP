#include "main/leveldata/KeyTableDire.hpp"
#include "main/leveldata/LevelData.hpp"

inline dq6::level::KeyTableDire* dq6::level::KeyTableDire::getRecord(int index)
{
    return (KeyTableDire*)binary_.getRecord(index, addr_, filename_, loadSwitch_);
}

const char* dq6::level::KeyTableDire::filename_ = "data/leveldata/dq6ds_keytable_dire.dat";
ExcelBinaryData dq6::level::KeyTableDire::binary_;
dss::File::LoadSwitch dq6::level::KeyTableDire::loadSwitch_;
void* dq6::level::KeyTableDire::addr_;

THUMB void dq6::level::KeyTableDire::setup()
{
    loadSwitch_ = (dss::File::LoadSwitch)levelData.getLoadType(197);
    binary_.setupHeader(filename_, loadSwitch_);
    addr_ = binary_.setup();
    getRecord(0);
}

THUMB void dq6::level::KeyTableDire::cleanup()
{
    binary_.cleanup(addr_);
}
