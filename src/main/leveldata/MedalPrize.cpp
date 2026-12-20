#include "main/leveldata/MedalPrize.hpp"
#include "main/leveldata/LevelData.hpp"

const char* dq6::level::MedalPrize::filename_ = "data/leveldata/dq6ds_medal_prize.dat";
ExcelBinaryData dq6::level::MedalPrize::binary_;
void* dq6::level::MedalPrize::addr_;
dss::File::LoadSwitch dq6::level::MedalPrize::loadSwitch_;
char dq6::level::MedalPrize::dataRegion[44];

THUMB void dq6::level::MedalPrize::setup()
{
    loadSwitch_ = (dss::File::LoadSwitch)levelData.getLoadType(135);
    binary_.setupHeader(filename_, loadSwitch_);
    addr_ = dataRegion;
    binary_.setup(sizeof(dataRegion));
    binary_.getRecord(0, addr_, filename_, loadSwitch_);
}

THUMB void dq6::level::MedalPrize::cleanup()
{
}
