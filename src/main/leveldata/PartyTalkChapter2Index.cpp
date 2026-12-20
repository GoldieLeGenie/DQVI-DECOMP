#include "main/leveldata/PartyTalkChapter2Index.hpp"
#include "main/leveldata/LevelData.hpp"

const char* dq6::level::PartyTalkChapter2Index::filename_ = "data/leveldata/dq6ds_partytalk_chapter2_index.dat";
ExcelBinaryData dq6::level::PartyTalkChapter2Index::binary_;
dss::File::LoadSwitch dq6::level::PartyTalkChapter2Index::loadSwitch_;
void* dq6::level::PartyTalkChapter2Index::addr_;

THUMB void dq6::level::PartyTalkChapter2Index::setup()
{
    loadSwitch_ = (dss::File::LoadSwitch)levelData.getLoadType(223);
    binary_.setupHeader(filename_, loadSwitch_);
    addr_ = binary_.setup();
    binary_.getRecord(0, addr_, filename_, loadSwitch_);
}

THUMB void dq6::level::PartyTalkChapter2Index::cleanup()
{
    binary_.cleanup(addr_);
}
