#include "main/leveldata/EndrollSeparate.hpp"
#include "main/leveldata/LevelData.hpp"

const char* dq6::level::EndrollSeparate::filename_ = "data/leveldata/dq6ds_endroll_separate.dat";
ExcelBinaryData dq6::level::EndrollSeparate::binary_;
void* dq6::level::EndrollSeparate::addr_;
dss::File::LoadSwitch dq6::level::EndrollSeparate::loadSwitch_;
char dq6::level::EndrollSeparate::dataRegion[0x14];

THUMB void dq6::level::EndrollSeparate::setup()
{
    loadSwitch_ = (dss::File::LoadSwitch)levelData.getLoadType(218);
    binary_.setupHeader(filename_, loadSwitch_);
    addr_ = dataRegion;
    binary_.setup(sizeof(dataRegion));
    binary_.getRecord(0, addr_, filename_, loadSwitch_);
}

THUMB void dq6::level::EndrollSeparate::cleanup()
{
}
