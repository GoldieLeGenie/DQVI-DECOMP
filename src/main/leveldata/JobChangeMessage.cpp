#include "main/leveldata/JobChangeMessage.hpp"
#include "main/leveldata/LevelData.hpp"

const char* dq6::level::JobChangeMessage::filename_ = "data/leveldata/dq6ds_job_change_message.dat";
ExcelBinaryData dq6::level::JobChangeMessage::binary_;
void* dq6::level::JobChangeMessage::addr_;
dss::File::LoadSwitch dq6::level::JobChangeMessage::loadSwitch_;
char dq6::level::JobChangeMessage::dataRegion[208];

THUMB void dq6::level::JobChangeMessage::setup()
{
    loadSwitch_ = (dss::File::LoadSwitch)levelData.getLoadType(139);
    binary_.setupHeader(filename_, loadSwitch_);
    addr_ = dataRegion;
    binary_.setup(sizeof(dataRegion));
    binary_.getRecord(0, addr_, filename_, loadSwitch_);
}

THUMB void dq6::level::JobChangeMessage::cleanup()
{
}
