#include "main/leveldata/PartyTalkChapter1.hpp"
#include "main/leveldata/LevelData.hpp"

const char* dq6::level::PartyTalkChapter1::filename_ = "data/leveldata/dq6ds_partytalk_chapter1.dat";
ExcelBinaryData dq6::level::PartyTalkChapter1::binary_;
dss::File::LoadSwitch dq6::level::PartyTalkChapter1::loadSwitch_;
void* dq6::level::PartyTalkChapter1::addr_;

THUMB void dq6::level::PartyTalkChapter1::setup()
{
    loadSwitch_ = (dss::File::LoadSwitch)levelData.getLoadType(220);
    binary_.setupHeader(filename_, loadSwitch_);
    addr_ = binary_.setup();
}

THUMB void dq6::level::PartyTalkChapter1::cleanup()
{
    binary_.cleanup(addr_);
}
