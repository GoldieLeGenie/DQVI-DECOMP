#include "main/leveldata/PartyTalkChapter3.hpp"
#include "main/leveldata/LevelData.hpp"

const char* dq6::level::PartyTalkChapter3::filename_ = "data/leveldata/dq6ds_partytalk_chapter3.dat";
ExcelBinaryData dq6::level::PartyTalkChapter3::binary_;
dss::File::LoadSwitch dq6::level::PartyTalkChapter3::loadSwitch_;
void* dq6::level::PartyTalkChapter3::addr_;

THUMB void dq6::level::PartyTalkChapter3::setup()
{
    loadSwitch_ = (dss::File::LoadSwitch)levelData.getLoadType(224);
    binary_.setupHeader(filename_, loadSwitch_);
    addr_ = binary_.setup();
}

THUMB void dq6::level::PartyTalkChapter3::cleanup()
{
    binary_.cleanup(addr_);
}
