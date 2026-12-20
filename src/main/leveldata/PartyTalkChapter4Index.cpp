#include "main/leveldata/PartyTalkChapter4Index.hpp"
#include "main/leveldata/LevelData.hpp"

const char* dq6::level::PartyTalkChapter4Index::filename_ = "data/leveldata/dq6ds_partytalk_chapter4_index.dat";
ExcelBinaryData dq6::level::PartyTalkChapter4Index::binary_;
dss::File::LoadSwitch dq6::level::PartyTalkChapter4Index::loadSwitch_;
void* dq6::level::PartyTalkChapter4Index::addr_;

THUMB void dq6::level::PartyTalkChapter4Index::setup()
{
    loadSwitch_ = (dss::File::LoadSwitch)levelData.getLoadType(227);
    binary_.setupHeader(filename_, loadSwitch_);
    addr_ = binary_.setup();
    binary_.getRecord(0, addr_, filename_, loadSwitch_);
}

THUMB void dq6::level::PartyTalkChapter4Index::cleanup()
{
    binary_.cleanup(addr_);
}
