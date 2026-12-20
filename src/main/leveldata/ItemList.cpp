#include "main/leveldata/ItemData.hpp"
#include "main/leveldata/LevelData.hpp"

inline dq6::level::ItemData* dq6::level::ItemData::getRecord(int index) { return (ItemData*)binary_.getRecord(index, addr_, filename_, loadSwitch_); }

const char* dq6::level::ItemData::filename_ = "data/leveldata/dq6ds_item_list.dat";
ExcelBinaryData dq6::level::ItemData::binary_;
void* dq6::level::ItemData::addr_;
dss::File::LoadSwitch dq6::level::ItemData::loadSwitch_;
char dq6::level::ItemData::dataRegion[11396];

THUMB void dq6::level::ItemData::setup()
{
    loadSwitch_ = (dss::File::LoadSwitch)levelData.getLoadType(30);
    binary_.setupHeader(filename_, loadSwitch_);
    addr_ = dataRegion;
    binary_.setup(sizeof(dataRegion));
    getRecord(0);
}
