#include "main/leveldata/NameMessage.hpp"
#include "main/leveldata/LevelData.hpp"

const char* dq6::level::NameMessage::filename_ = "data/leveldata/dq6ds_name_message.dat";
ExcelBinaryData dq6::level::NameMessage::binary_;
void* dq6::level::NameMessage::addr_;
dss::File::LoadSwitch dq6::level::NameMessage::loadSwitch_;
char dq6::level::NameMessage::dataRegion[328];

THUMB void dq6::level::NameMessage::setup()
{
    loadSwitch_ = (dss::File::LoadSwitch)levelData.getLoadType(138);
    binary_.setupHeader(filename_, loadSwitch_);
    addr_ = dataRegion;
    binary_.setup(sizeof(dataRegion));
    binary_.getRecord(0, addr_, filename_, loadSwitch_);
}

THUMB void dq6::level::NameMessage::cleanup()
{
}
