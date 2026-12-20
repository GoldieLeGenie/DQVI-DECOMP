#include "main/leveldata/DresserRankList.hpp"
#include "main/leveldata/LevelData.hpp"

const char* dq6::level::DresserRankList::filename_ = "data/leveldata/dq6ds_dresser_rank_list.dat";
ExcelBinaryData dq6::level::DresserRankList::binary_;
dss::File::LoadSwitch dq6::level::DresserRankList::loadSwitch_;
void* dq6::level::DresserRankList::addr_;

THUMB void dq6::level::DresserRankList::setup()
{
    loadSwitch_ = (dss::File::LoadSwitch)levelData.getLoadType(143);
    binary_.setupHeader(filename_, loadSwitch_);
    addr_ = binary_.setup();
    binary_.getRecord(0, addr_, filename_, loadSwitch_);
}

THUMB void dq6::level::DresserRankList::cleanup()
{
    binary_.cleanup(addr_);
}
