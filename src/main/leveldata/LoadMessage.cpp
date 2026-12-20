#include "main/leveldata/LoadMessage.hpp"
#include "main/leveldata/LevelData.hpp"

const char* dq6::level::LoadMessage::filename_ = "data/leveldata/dq6ds_load_message.dat";
ExcelBinaryData dq6::level::LoadMessage::binary_;
void* dq6::level::LoadMessage::addr_;
dss::File::LoadSwitch dq6::level::LoadMessage::loadSwitch_;
char dq6::level::LoadMessage::dataRegion[144];

THUMB void dq6::level::LoadMessage::setup()
{
    loadSwitch_ = (dss::File::LoadSwitch)levelData.getLoadType(149);
    binary_.setupHeader(filename_, loadSwitch_);
    addr_ = dataRegion;
    binary_.setup(sizeof(dataRegion));
    binary_.getRecord(0, addr_, filename_, loadSwitch_);
}

