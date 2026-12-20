#include "main/leveldata/SurechigaiMessage.hpp"
#include "main/leveldata/LevelData.hpp"

const char* dq6::level::SurechigaiMessage::filename_ = "data/leveldata/dq6ds_surechigai_message.dat";
ExcelBinaryData dq6::level::SurechigaiMessage::binary_;
void* dq6::level::SurechigaiMessage::addr_;
dss::File::LoadSwitch dq6::level::SurechigaiMessage::loadSwitch_;
char dq6::level::SurechigaiMessage::dataRegion[0x1e8];

THUMB void dq6::level::SurechigaiMessage::setup()
{
    loadSwitch_ = (dss::File::LoadSwitch)levelData.getLoadType(156);
    binary_.setupHeader(filename_, loadSwitch_);
    addr_ = dataRegion;
    binary_.setup(sizeof(dataRegion));
    binary_.getRecord(0, addr_, filename_, loadSwitch_);
}

THUMB void dq6::level::SurechigaiMessage::cleanup()
{
}
