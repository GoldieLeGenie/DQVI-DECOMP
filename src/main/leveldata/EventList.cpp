#include "main/leveldata/EventList.hpp"
#include "main/leveldata/LevelData.hpp"

const char* dq6::level::EventList::filename_ = "data/leveldata/dq6ds_event_list.dat";
ExcelBinaryData dq6::level::EventList::binary_;
dss::File::LoadSwitch dq6::level::EventList::loadSwitch_;
void* dq6::level::EventList::addr_;

THUMB void dq6::level::EventList::setup()
{
    loadSwitch_ = (dss::File::LoadSwitch)levelData.getLoadType(201);
    binary_.setupHeader(filename_, loadSwitch_);
    addr_ = binary_.setup();
}

THUMB void dq6::level::EventList::cleanup()
{
    binary_.cleanup(addr_);
}
