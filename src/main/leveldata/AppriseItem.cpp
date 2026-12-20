#include "main/leveldata/AppriseItem.hpp"
#include "main/leveldata/LevelData.hpp"

const char* dq6::level::AppriseItem::filename_ = "data/leveldata/dq6ds_apprise_item.dat";
ExcelBinaryData dq6::level::AppriseItem::binary_;
void* dq6::level::AppriseItem::addr_;
dss::File::LoadSwitch dq6::level::AppriseItem::loadSwitch_;
char dq6::level::AppriseItem::dataRegion[400];

THUMB void dq6::level::AppriseItem::setup()
{
    loadSwitch_ = (dss::File::LoadSwitch)levelData.getLoadType(31);
    binary_.setupHeader(filename_, loadSwitch_);
    addr_ = dataRegion;
    binary_.setup(sizeof(dataRegion));
}
