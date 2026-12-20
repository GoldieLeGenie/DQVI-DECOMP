#include "main/leveldata/MapChurch.hpp"
#include "main/leveldata/LevelData.hpp"

inline dq6::level::MapChurch* dq6::level::MapChurch::getRecord(int index)
{
    return (MapChurch*)binary_.getRecord(index, addr_, filename_, loadSwitch_);
}

const char* dq6::level::MapChurch::filename_ = "data/leveldata/dq6ds_map_church.dat";
ExcelBinaryData dq6::level::MapChurch::binary_;
dss::File::LoadSwitch dq6::level::MapChurch::loadSwitch_;
void* dq6::level::MapChurch::addr_;

THUMB void dq6::level::MapChurch::setup()
{
    loadSwitch_ = (dss::File::LoadSwitch)levelData.getLoadType(46);
    binary_.setupHeader(filename_, loadSwitch_);
    addr_ = binary_.setup();
    getRecord(0);
}

THUMB void dq6::level::MapChurch::cleanup()
{
    binary_.cleanup(addr_);
}
