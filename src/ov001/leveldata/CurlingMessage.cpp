#include "main/leveldata/CurlingMessage.hpp"
#include "main/leveldata/LevelData.hpp"

const char* dq6::level::CurlingMessage::filename_ = "data/leveldata/dq6ds_curling_message.dat";
ExcelBinaryData dq6::level::CurlingMessage::binary_;
void* dq6::level::CurlingMessage::addr_;
dss::File::LoadSwitch dq6::level::CurlingMessage::loadSwitch_;
char dq6::level::CurlingMessage::dataRegion[0xa8];

THUMB void dq6::level::CurlingMessage::setup()
{
    loadSwitch_ = (dss::File::LoadSwitch)levelData.getLoadType(104);
    binary_.setupHeader(filename_, loadSwitch_);
    addr_ = dataRegion;
    binary_.setup(sizeof(dataRegion));
    binary_.getRecord(0, addr_, filename_, loadSwitch_);
}

THUMB void dq6::level::CurlingMessage::cleanup()
{
}
