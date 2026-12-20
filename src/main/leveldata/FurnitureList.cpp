#include "main/leveldata/FurnitureList.hpp"
#include "main/leveldata/LevelData.hpp"

inline dq6::level::FurnitureList* dq6::level::FurnitureList::getRecord(int index)
{
    return (FurnitureList*)binary_.getRecord(index, addr_, filename_, loadSwitch_);
}

const char* dq6::level::FurnitureList::filename_ = "data/leveldata/dq6ds_furniture_list.dat";
ExcelBinaryData dq6::level::FurnitureList::binary_;
dss::File::LoadSwitch dq6::level::FurnitureList::loadSwitch_;
void* dq6::level::FurnitureList::addr_;

THUMB void dq6::level::FurnitureList::setup()
{
    loadSwitch_ = (dss::File::LoadSwitch)levelData.getLoadType(180);
    binary_.setupHeader(filename_, loadSwitch_);
    addr_ = binary_.setup();
    getRecord(0);
}

THUMB void dq6::level::FurnitureList::cleanup()
{
    binary_.cleanup(addr_);
}
