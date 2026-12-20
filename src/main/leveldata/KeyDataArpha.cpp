#include "main/leveldata/KeyDataArpha.hpp"
#include "main/leveldata/LevelData.hpp"

inline dq6::level::KeyDataArpha* dq6::level::KeyDataArpha::getRecord(int index)
{
    return (KeyDataArpha*)binary_.getRecord(index, addr_, filename_, loadSwitch_);
}

const char* dq6::level::KeyDataArpha::filename_ = "data/leveldata/dq6ds_keydata_arpha.dat";
ExcelBinaryData dq6::level::KeyDataArpha::binary_;
dss::File::LoadSwitch dq6::level::KeyDataArpha::loadSwitch_;
void* dq6::level::KeyDataArpha::addr_;

THUMB void dq6::level::KeyDataArpha::setup()
{
    loadSwitch_ = (dss::File::LoadSwitch)levelData.getLoadType(194);
    binary_.setupHeader(filename_, loadSwitch_);
    addr_ = binary_.setup();
    getRecord(0);
}

THUMB void dq6::level::KeyDataArpha::cleanup()
{
    binary_.cleanup(addr_);
}
