#include "main/leveldata/SplitMessage.hpp"
#include "main/leveldata/LevelData.hpp"

const char* dq6::level::SplitMessage::filename_ = "data/leveldata/dq6ds_split_message.dat";
ExcelBinaryData dq6::level::SplitMessage::binary_;
void* dq6::level::SplitMessage::addr_;
dss::File::LoadSwitch dq6::level::SplitMessage::loadSwitch_;
char dq6::level::SplitMessage::dataRegion[3160];

THUMB void dq6::level::SplitMessage::setup()
{
    loadSwitch_ = (dss::File::LoadSwitch)levelData.getLoadType(8);
    binary_.setupHeader(filename_, loadSwitch_);
    addr_ = dataRegion;
    binary_.setup(sizeof(dataRegion));
}
