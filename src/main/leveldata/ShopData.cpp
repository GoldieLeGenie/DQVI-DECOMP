#include "main/leveldata/ShopData.hpp"
#include "main/leveldata/LevelData.hpp"

const char* dq6::level::ShopData::filename_ = "data/leveldata/dq6ds_shop_data.dat";
ExcelBinaryData dq6::level::ShopData::binary_;
void* dq6::level::ShopData::addr_;
dss::File::LoadSwitch dq6::level::ShopData::loadSwitch_;
char dq6::level::ShopData::dataRegion[80];

THUMB void dq6::level::ShopData::setup()
{
    loadSwitch_ = (dss::File::LoadSwitch)levelData.getLoadType(118);
    binary_.setupHeader(filename_, loadSwitch_);
    addr_ = dataRegion;
    binary_.setup(sizeof(dataRegion));
}
