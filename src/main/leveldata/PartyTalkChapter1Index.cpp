#include "main/leveldata/PartyTalkChapter1Index.hpp"
#include "main/leveldata/LevelData.hpp"

const char* dq6::level::PartyTalkChapter1Index::filename_ = "data/leveldata/dq6ds_partytalk_chapter1_index.dat";
ExcelBinaryData dq6::level::PartyTalkChapter1Index::binary_;
dss::File::LoadSwitch dq6::level::PartyTalkChapter1Index::loadSwitch_;
void* dq6::level::PartyTalkChapter1Index::addr_;

THUMB void dq6::level::PartyTalkChapter1Index::setup()
{
    loadSwitch_ = (dss::File::LoadSwitch)levelData.getLoadType(221);
    binary_.setupHeader(filename_, loadSwitch_);
    addr_ = binary_.setup();
    binary_.getRecord(0, addr_, filename_, loadSwitch_);
}

THUMB void dq6::level::PartyTalkChapter1Index::cleanup()
{
    binary_.cleanup(addr_);
}
