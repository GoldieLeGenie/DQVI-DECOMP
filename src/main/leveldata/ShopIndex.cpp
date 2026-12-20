#include "main/leveldata/ShopIndex.hpp"
#include "main/leveldata/LevelData.hpp"

inline dq6::level::ShopIndex* dq6::level::ShopIndex::getRecord(int index)
{
    return (ShopIndex*)binary_.getRecord(index, addr_, filename_, loadSwitch_);
}

const char* dq6::level::ShopIndex::filename_ = "data/leveldata/dq6ds_shop_index.dat";
ExcelBinaryData dq6::level::ShopIndex::binary_;
void* dq6::level::ShopIndex::addr_;
dss::File::LoadSwitch dq6::level::ShopIndex::loadSwitch_;
char dq6::level::ShopIndex::dataRegion[188];

THUMB void dq6::level::ShopIndex::setup()
{
    loadSwitch_ = (dss::File::LoadSwitch)levelData.getLoadType(115);
    binary_.setupHeader(filename_, loadSwitch_);
    addr_ = dataRegion;
    binary_.setup(sizeof(dataRegion));
    getRecord(0);
}
