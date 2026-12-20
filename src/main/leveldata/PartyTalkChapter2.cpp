#include "main/leveldata/PartyTalkChapter2.hpp"
#include "main/leveldata/LevelData.hpp"

const char* dq6::level::PartyTalkChapter2::filename_ = "data/leveldata/dq6ds_partytalk_chapter2.dat";
ExcelBinaryData dq6::level::PartyTalkChapter2::binary_;
dss::File::LoadSwitch dq6::level::PartyTalkChapter2::loadSwitch_;
void* dq6::level::PartyTalkChapter2::addr_;

THUMB void dq6::level::PartyTalkChapter2::setup()
{
    loadSwitch_ = (dss::File::LoadSwitch)levelData.getLoadType(222);
    binary_.setupHeader(filename_, loadSwitch_);
    addr_ = binary_.setup();
}

THUMB void dq6::level::PartyTalkChapter2::cleanup()
{
    binary_.cleanup(addr_);
}
