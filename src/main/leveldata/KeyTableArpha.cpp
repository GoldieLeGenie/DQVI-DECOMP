#include "main/leveldata/KeyTableArpha.hpp"
#include "main/leveldata/LevelData.hpp"

inline dq6::level::KeyTableArpha* dq6::level::KeyTableArpha::getRecord(int index)
{
    return (KeyTableArpha*)binary_.getRecord(index, addr_, filename_, loadSwitch_);
}

const char* dq6::level::KeyTableArpha::filename_ = "data/leveldata/dq6ds_keytable_arpha.dat";
ExcelBinaryData dq6::level::KeyTableArpha::binary_;
dss::File::LoadSwitch dq6::level::KeyTableArpha::loadSwitch_;
void* dq6::level::KeyTableArpha::addr_;

THUMB void dq6::level::KeyTableArpha::setup()
{
    loadSwitch_ = (dss::File::LoadSwitch)levelData.getLoadType(196);
    binary_.setupHeader(filename_, loadSwitch_);
    addr_ = binary_.setup();
    getRecord(0);
}

THUMB void dq6::level::KeyTableArpha::cleanup()
{
    binary_.cleanup(addr_);
}
