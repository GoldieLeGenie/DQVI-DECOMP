#include "main/leveldata/FukuroItem.hpp"
#include "main/leveldata/LevelData.hpp"

inline dq6::level::FukuroItem* dq6::level::FukuroItem::getRecord(int index)
{
    return (FukuroItem*)binary_.getRecord(index, addr_, filename_, loadSwitch_);
}

const char* dq6::level::FukuroItem::filename_ = "data/leveldata/dq6ds_fukuro_item.dat";
ExcelBinaryData dq6::level::FukuroItem::binary_;
dss::File::LoadSwitch dq6::level::FukuroItem::loadSwitch_;
void* dq6::level::FukuroItem::addr_;

THUMB void dq6::level::FukuroItem::setup()
{
    loadSwitch_ = (dss::File::LoadSwitch)levelData.getLoadType(211);
    binary_.setupHeader(filename_, loadSwitch_);
    addr_ = binary_.setup();
    getRecord(0);
}

THUMB void dq6::level::FukuroItem::cleanup()
{
    binary_.cleanup(addr_);
}
