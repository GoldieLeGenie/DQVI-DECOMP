#include "main/leveldata/KeyTableJK.hpp"
#include "main/leveldata/LevelData.hpp"

inline dq6::level::KeyTableJK* dq6::level::KeyTableJK::getRecord(int index)
{
    return (KeyTableJK*)binary_.getRecord(index, addr_, filename_, loadSwitch_);
}

const char* dq6::level::KeyTableJK::filename_ = "data/leveldata/dq6ds_keytable_jk.dat";
ExcelBinaryData dq6::level::KeyTableJK::binary_;
dss::File::LoadSwitch dq6::level::KeyTableJK::loadSwitch_;
void* dq6::level::KeyTableJK::addr_;

THUMB void dq6::level::KeyTableJK::setup()
{
    loadSwitch_ = (dss::File::LoadSwitch)levelData.getLoadType(193);
    binary_.setupHeader(filename_, loadSwitch_);
    addr_ = binary_.setup();
    getRecord(0);
}

THUMB void dq6::level::KeyTableJK::cleanup()
{
    binary_.cleanup(addr_);
}
