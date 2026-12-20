#include "main/leveldata/EventFlag.hpp"
#include "main/leveldata/LevelData.hpp"

const char* dq6::level::EventFlag::filename_ = "data/leveldata/dq6ds_event_flag.dat";
ExcelBinaryData dq6::level::EventFlag::binary_;
dss::File::LoadSwitch dq6::level::EventFlag::loadSwitch_;
void* dq6::level::EventFlag::addr_;

THUMB void dq6::level::EventFlag::setup()
{
    loadSwitch_ = (dss::File::LoadSwitch)levelData.getLoadType(200);
    binary_.setupHeader(filename_, loadSwitch_);
    addr_ = binary_.setup();
}

THUMB void dq6::level::EventFlag::cleanup()
{
    binary_.cleanup(addr_);
}
