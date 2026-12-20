#include "main/leveldata/DreamActorList.hpp"
#include "main/leveldata/LevelData.hpp"

const char* dq6::level::DreamActorList::filename_ = "data/leveldata/dq6ds_dream_actor_list.dat";
ExcelBinaryData dq6::level::DreamActorList::binary_;
dss::File::LoadSwitch dq6::level::DreamActorList::loadSwitch_;
void* dq6::level::DreamActorList::addr_;

THUMB void dq6::level::DreamActorList::setup()
{
    loadSwitch_ = (dss::File::LoadSwitch)levelData.getLoadType(154);
    binary_.setupHeader(filename_, loadSwitch_);
    addr_ = binary_.setup();
    binary_.getRecord(0, addr_, filename_, loadSwitch_);
}

THUMB void dq6::level::DreamActorList::cleanup()
{
    binary_.cleanup(addr_);
}
