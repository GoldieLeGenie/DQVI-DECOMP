#include "main/leveldata/GiftMessage.hpp"
#include "main/leveldata/LevelData.hpp"

const char* dq6::level::GiftMessage::filename_ = "data/leveldata/dq6ds_gift_message.dat";
ExcelBinaryData dq6::level::GiftMessage::binary_;
void* dq6::level::GiftMessage::addr_;
dss::File::LoadSwitch dq6::level::GiftMessage::loadSwitch_;
char dq6::level::GiftMessage::dataRegion[184];

THUMB void dq6::level::GiftMessage::setup()
{
    loadSwitch_ = (dss::File::LoadSwitch)levelData.getLoadType(130);
    binary_.setupHeader(filename_, loadSwitch_);
    addr_ = dataRegion;
    binary_.setup(sizeof(dataRegion));
    binary_.getRecord(0, addr_, filename_, loadSwitch_);
}

THUMB void dq6::level::GiftMessage::cleanup()
{
}
