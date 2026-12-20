#include "main/leveldata/FloorList.hpp"
#include "main/leveldata/LevelData.hpp"

inline dq6::level::FloorList* dq6::level::FloorList::getRecord(int index)
{
    return (FloorList*)binary_.getRecord(index, addr_, filename_, loadSwitch_);
}

const char* dq6::level::FloorList::filename_ = "data/leveldata/dq6ds_floor_list.dat";
ExcelBinaryData dq6::level::FloorList::binary_;
void* dq6::level::FloorList::addr_;
dss::File::LoadSwitch dq6::level::FloorList::loadSwitch_;
char dq6::level::FloorList::dataRegion[17008];

THUMB void dq6::level::FloorList::setup()
{
    loadSwitch_ = (dss::File::LoadSwitch)levelData.getLoadType(1);
    binary_.setupHeader(filename_, loadSwitch_);
    addr_ = dataRegion;
    binary_.setup(sizeof(dataRegion));
    getRecord(0);
}
