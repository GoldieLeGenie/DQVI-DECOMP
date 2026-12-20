#include "main/leveldata/DreamResultList.hpp"
#include "main/leveldata/LevelData.hpp"

const char* dq6::level::DreamResultList::filename_ = "data/leveldata/dq6ds_dream_result_list.dat";
ExcelBinaryData dq6::level::DreamResultList::binary_;
dss::File::LoadSwitch dq6::level::DreamResultList::loadSwitch_;
void* dq6::level::DreamResultList::addr_;

THUMB void dq6::level::DreamResultList::setup()
{
    loadSwitch_ = (dss::File::LoadSwitch)levelData.getLoadType(155);
    binary_.setupHeader(filename_, loadSwitch_);
    addr_ = binary_.setup();
    binary_.getRecord(0, addr_, filename_, loadSwitch_);
}

THUMB void dq6::level::DreamResultList::cleanup()
{
    binary_.cleanup(addr_);
}
