#include "main/leveldata/ShopMessage.hpp"
#include "main/leveldata/LevelData.hpp"

const char* dq6::level::ShopMessage::filename_ = "data/leveldata/dq6ds_shop_message.dat";
ExcelBinaryData dq6::level::ShopMessage::binary_;
void* dq6::level::ShopMessage::addr_;
dss::File::LoadSwitch dq6::level::ShopMessage::loadSwitch_;
char dq6::level::ShopMessage::dataRegion[780];

THUMB void dq6::level::ShopMessage::setup()
{
    loadSwitch_ = (dss::File::LoadSwitch)levelData.getLoadType(121);
    binary_.setupHeader(filename_, loadSwitch_);
    addr_ = dataRegion;
    binary_.setup(sizeof(dataRegion));
    binary_.getRecord(0, addr_, filename_, loadSwitch_);
}

THUMB void dq6::level::ShopMessage::cleanup()
{
}
