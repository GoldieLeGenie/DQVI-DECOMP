#include "main/leveldata/EventJob.hpp"
#include "main/leveldata/LevelData.hpp"

const char* dq6::level::EventJob::filename_ = "data/leveldata/dq6ds_event_job.dat";
ExcelBinaryData dq6::level::EventJob::binary_;
dss::File::LoadSwitch dq6::level::EventJob::loadSwitch_;
void* dq6::level::EventJob::addr_;

THUMB void dq6::level::EventJob::setup()
{
    loadSwitch_ = (dss::File::LoadSwitch)levelData.getLoadType(202);
    binary_.setupHeader(filename_, loadSwitch_);
    addr_ = binary_.setup();
    binary_.getRecord(0, addr_, filename_, loadSwitch_);
}

THUMB void dq6::level::EventJob::cleanup()
{
    binary_.cleanup(addr_);
}
