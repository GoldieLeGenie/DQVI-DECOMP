#include "main/leveldata/PartyTalkChapterEndingIndex.hpp"
#include "main/leveldata/LevelData.hpp"

const char* dq6::level::PartyTalkChapterEndingIndex::filename_ = "data/leveldata/dq6ds_partytalk_chapter_ending_index.dat";
ExcelBinaryData dq6::level::PartyTalkChapterEndingIndex::binary_;
dss::File::LoadSwitch dq6::level::PartyTalkChapterEndingIndex::loadSwitch_;
void* dq6::level::PartyTalkChapterEndingIndex::addr_;

THUMB void dq6::level::PartyTalkChapterEndingIndex::setup()
{
    loadSwitch_ = (dss::File::LoadSwitch)levelData.getLoadType(229);
    binary_.setupHeader(filename_, loadSwitch_);
    addr_ = binary_.setup();
    binary_.getRecord(0, addr_, filename_, loadSwitch_);
}

THUMB void dq6::level::PartyTalkChapterEndingIndex::cleanup()
{
    binary_.cleanup(addr_);
}
