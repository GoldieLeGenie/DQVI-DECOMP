#include "main/leveldata/DreamSpeakingList.hpp"
#include "main/leveldata/LevelData.hpp"

const char* dq6::level::DreamSpeakingList::filename_ = "data/leveldata/dq6ds_dream_speaking_list.dat";
ExcelBinaryData dq6::level::DreamSpeakingList::binary_;
dss::File::LoadSwitch dq6::level::DreamSpeakingList::loadSwitch_;
void* dq6::level::DreamSpeakingList::addr_;

THUMB void dq6::level::DreamSpeakingList::setup()
{
    loadSwitch_ = (dss::File::LoadSwitch)levelData.getLoadType(157);
    binary_.setupHeader(filename_, loadSwitch_);
    addr_ = binary_.setup();
    binary_.getRecord(0, addr_, filename_, loadSwitch_);
}

THUMB void dq6::level::DreamSpeakingList::cleanup()
{
    binary_.cleanup(addr_);
}
