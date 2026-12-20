#include "main/leveldata/ChurchMessage.hpp"
#include "main/leveldata/LevelData.hpp"

const char* dq6::level::ChurchMessage::filename_ = "data/leveldata/dq6ds_church_message.dat";
ExcelBinaryData dq6::level::ChurchMessage::binary_;
void* dq6::level::ChurchMessage::addr_;
dss::File::LoadSwitch dq6::level::ChurchMessage::loadSwitch_;
char dq6::level::ChurchMessage::dataRegion[528];

THUMB void dq6::level::ChurchMessage::setup()
{
    loadSwitch_ = (dss::File::LoadSwitch)levelData.getLoadType(123);
    binary_.setupHeader(filename_, loadSwitch_);
    addr_ = dataRegion;
    binary_.setup(sizeof(dataRegion));
}

THUMB void dq6::level::ChurchMessage::cleanup()
{
}
