#include "main/leveldata/KeyDataJK.hpp"
#include "main/leveldata/LevelData.hpp"

inline dq6::level::KeyDataJK* dq6::level::KeyDataJK::getRecord(int index)
{
    return (KeyDataJK*)binary_.getRecord(index, addr_, filename_, loadSwitch_);
}

const char* dq6::level::KeyDataJK::filename_ = "data/leveldata/dq6ds_keydata_jk.dat";
ExcelBinaryData dq6::level::KeyDataJK::binary_;
dss::File::LoadSwitch dq6::level::KeyDataJK::loadSwitch_;
void* dq6::level::KeyDataJK::addr_;

THUMB void dq6::level::KeyDataJK::setup()
{
    loadSwitch_ = (dss::File::LoadSwitch)levelData.getLoadType(191);
    binary_.setupHeader(filename_, loadSwitch_);
    addr_ = binary_.setup();
    getRecord(0);
}

THUMB void dq6::level::KeyDataJK::cleanup()
{
    binary_.cleanup(addr_);
}
