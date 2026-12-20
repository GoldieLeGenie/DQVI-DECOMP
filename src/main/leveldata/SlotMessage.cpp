#include "main/leveldata/SlotMessage.hpp"
#include "main/leveldata/LevelData.hpp"

const char* dq6::level::SlotMessage::filename_ = "data/leveldata/dq6ds_slot_message.dat";
ExcelBinaryData dq6::level::SlotMessage::binary_;
void* dq6::level::SlotMessage::addr_;
dss::File::LoadSwitch dq6::level::SlotMessage::loadSwitch_;
char dq6::level::SlotMessage::dataRegion[80];

THUMB void dq6::level::SlotMessage::setup()
{
    loadSwitch_ = (dss::File::LoadSwitch)levelData.getLoadType(133);
    binary_.setupHeader(filename_, loadSwitch_);
    addr_ = dataRegion;
    binary_.setup(sizeof(dataRegion));
    binary_.getRecord(0, addr_, filename_, loadSwitch_);
}

THUMB void dq6::level::SlotMessage::cleanup()
{
}
