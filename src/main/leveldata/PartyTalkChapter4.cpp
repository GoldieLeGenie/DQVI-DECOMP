#include "main/leveldata/PartyTalkChapter4.hpp"
#include "main/leveldata/LevelData.hpp"

const char* dq6::level::PartyTalkChapter4::filename_ = "data/leveldata/dq6ds_partytalk_chapter4.dat";
ExcelBinaryData dq6::level::PartyTalkChapter4::binary_;
dss::File::LoadSwitch dq6::level::PartyTalkChapter4::loadSwitch_;
void* dq6::level::PartyTalkChapter4::addr_;

THUMB void dq6::level::PartyTalkChapter4::setup()
{
    loadSwitch_ = (dss::File::LoadSwitch)levelData.getLoadType(226);
    binary_.setupHeader(filename_, loadSwitch_);
    addr_ = binary_.setup();
}

THUMB void dq6::level::PartyTalkChapter4::cleanup()
{
    binary_.cleanup(addr_);
}
