#include "main/leveldata/PartyTalkChapterEnding.hpp"
#include "main/leveldata/LevelData.hpp"

const char* dq6::level::PartyTalkChapterEnding::filename_ = "data/leveldata/dq6ds_partytalk_chapter_ending.dat";
ExcelBinaryData dq6::level::PartyTalkChapterEnding::binary_;
dss::File::LoadSwitch dq6::level::PartyTalkChapterEnding::loadSwitch_;
void* dq6::level::PartyTalkChapterEnding::addr_;

THUMB void dq6::level::PartyTalkChapterEnding::setup()
{
    loadSwitch_ = (dss::File::LoadSwitch)levelData.getLoadType(228);
    binary_.setupHeader(filename_, loadSwitch_);
    addr_ = binary_.setup();
}

THUMB void dq6::level::PartyTalkChapterEnding::cleanup()
{
    binary_.cleanup(addr_);
}
