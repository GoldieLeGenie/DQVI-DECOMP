#include "main/leveldata/PracticeMessage.hpp"
#include "main/leveldata/LevelData.hpp"

const char* dq6::level::PracticeMessage::filename_ = "data/leveldata/dq6ds_practice_message.dat";
ExcelBinaryData dq6::level::PracticeMessage::binary_;
void* dq6::level::PracticeMessage::addr_;
dss::File::LoadSwitch dq6::level::PracticeMessage::loadSwitch_;
char dq6::level::PracticeMessage::dataRegion[0x40];

THUMB void dq6::level::PracticeMessage::setup()
{
    loadSwitch_ = (dss::File::LoadSwitch)levelData.getLoadType(147);
    binary_.setupHeader(filename_, loadSwitch_);
    addr_ = dataRegion;
    binary_.setup(sizeof(dataRegion));
    binary_.getRecord(0, addr_, filename_, loadSwitch_);
}

THUMB void dq6::level::PracticeMessage::cleanup()
{
}
