#include "main/leveldata/PartyTalkChapter3Index.hpp"
#include "main/leveldata/LevelData.hpp"

const char* dq6::level::PartyTalkChapter3Index::filename_ = "data/leveldata/dq6ds_partytalk_chapter3_index.dat";
ExcelBinaryData dq6::level::PartyTalkChapter3Index::binary_;
dss::File::LoadSwitch dq6::level::PartyTalkChapter3Index::loadSwitch_;
void* dq6::level::PartyTalkChapter3Index::addr_;

THUMB void dq6::level::PartyTalkChapter3Index::setup()
{
    loadSwitch_ = (dss::File::LoadSwitch)levelData.getLoadType(225);
    binary_.setupHeader(filename_, loadSwitch_);
    addr_ = binary_.setup();
    binary_.getRecord(0, addr_, filename_, loadSwitch_);
}

THUMB void dq6::level::PartyTalkChapter3Index::cleanup()
{
    binary_.cleanup(addr_);
}
