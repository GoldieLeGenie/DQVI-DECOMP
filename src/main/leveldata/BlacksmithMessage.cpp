#include "main/leveldata/BlacksmithMessage.hpp"
#include "main/leveldata/LevelData.hpp"

const char* dq6::level::BlacksmithMessage::filename_ = "data/leveldata/dq6ds_blacksmith_message.dat";
ExcelBinaryData dq6::level::BlacksmithMessage::binary_;
void* dq6::level::BlacksmithMessage::addr_;
dss::File::LoadSwitch dq6::level::BlacksmithMessage::loadSwitch_;
char dq6::level::BlacksmithMessage::dataRegion[208];

THUMB void dq6::level::BlacksmithMessage::setup()
{
    loadSwitch_ = (dss::File::LoadSwitch)levelData.getLoadType(137);
    binary_.setupHeader(filename_, loadSwitch_);
    addr_ = dataRegion;
    binary_.setup(sizeof(dataRegion));
    binary_.getRecord(0, addr_, filename_, loadSwitch_);
}

THUMB void dq6::level::BlacksmithMessage::cleanup()
{
}
