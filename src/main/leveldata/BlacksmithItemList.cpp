#include "main/leveldata/BlacksmithItemList.hpp"
#include "main/leveldata/LevelData.hpp"

const char* dq6::level::BlacksmithItemList::filename_ = "data/leveldata/dq6ds_blacksmith_item_list.dat";
ExcelBinaryData dq6::level::BlacksmithItemList::binary_;
void* dq6::level::BlacksmithItemList::addr_;
dss::File::LoadSwitch dq6::level::BlacksmithItemList::loadSwitch_;
char dq6::level::BlacksmithItemList::dataRegion[148];

THUMB void dq6::level::BlacksmithItemList::setup()
{
    loadSwitch_ = (dss::File::LoadSwitch)levelData.getLoadType(141);
    binary_.setupHeader(filename_, loadSwitch_);
    addr_ = dataRegion;
    binary_.setup(sizeof(dataRegion));
    binary_.getRecord(0, addr_, filename_, loadSwitch_);
}

THUMB void dq6::level::BlacksmithItemList::cleanup()
{
}
