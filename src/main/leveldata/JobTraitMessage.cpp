#include "main/leveldata/JobTraitMessage.hpp"
#include "main/leveldata/LevelData.hpp"

const char* dq6::level::JobTraitMessage::filename_ = "data/leveldata/dq6ds_job_trait_message.dat";
ExcelBinaryData dq6::level::JobTraitMessage::binary_;
void* dq6::level::JobTraitMessage::addr_;
dss::File::LoadSwitch dq6::level::JobTraitMessage::loadSwitch_;
char dq6::level::JobTraitMessage::dataRegion[380];

THUMB void dq6::level::JobTraitMessage::setup()
{
    loadSwitch_ = (dss::File::LoadSwitch)levelData.getLoadType(136);
    binary_.setupHeader(filename_, loadSwitch_);
    addr_ = dataRegion;
    binary_.setup(sizeof(dataRegion));
    binary_.getRecord(0, addr_, filename_, loadSwitch_);
}

THUMB void dq6::level::JobTraitMessage::cleanup()
{
}
