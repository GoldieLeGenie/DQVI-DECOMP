#include "ov001/leveldata/MirrorMessage.hpp"
#include "main/leveldata/LevelData.hpp"

const char* dq6::level::MirrorMessage::filename_ = "data/leveldata/dq6ds_mirror_message.dat";
ExcelBinaryData dq6::level::MirrorMessage::binary_;
void* dq6::level::MirrorMessage::addr_;
dss::File::LoadSwitch dq6::level::MirrorMessage::loadSwitch_;
char dq6::level::MirrorMessage::dataRegion[0x264];

THUMB void dq6::level::MirrorMessage::setup()
{
    loadSwitch_ = (dss::File::LoadSwitch)levelData.getLoadType(170);
    binary_.setupHeader(filename_, loadSwitch_);
    addr_ = dataRegion;
    binary_.setup(sizeof(dataRegion));
    binary_.getRecord(0, addr_, filename_, loadSwitch_);
}

THUMB void dq6::level::MirrorMessage::cleanup()
{
}
