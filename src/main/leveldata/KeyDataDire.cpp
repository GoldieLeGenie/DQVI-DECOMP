#include "main/leveldata/KeyDataDire.hpp"
#include "main/leveldata/LevelData.hpp"

inline dq6::level::KeyDataDire* dq6::level::KeyDataDire::getRecord(int index)
{
    return (KeyDataDire*)binary_.getRecord(index, addr_, filename_, loadSwitch_);
}

const char* dq6::level::KeyDataDire::filename_ = "data/leveldata/dq6ds_keydata_dire.dat";
ExcelBinaryData dq6::level::KeyDataDire::binary_;
dss::File::LoadSwitch dq6::level::KeyDataDire::loadSwitch_;
void* dq6::level::KeyDataDire::addr_;

THUMB void dq6::level::KeyDataDire::setup()
{
    loadSwitch_ = (dss::File::LoadSwitch)levelData.getLoadType(195);
    binary_.setupHeader(filename_, loadSwitch_);
    addr_ = binary_.setup();
    getRecord(0);
}

THUMB void dq6::level::KeyDataDire::cleanup()
{
    binary_.cleanup(addr_);
}
