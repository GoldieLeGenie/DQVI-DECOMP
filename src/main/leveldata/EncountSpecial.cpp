#include "main/leveldata/EncountSpecial.hpp"
#include "main/leveldata/LevelData.hpp"

const char* dq6::level::EncountSpecial::filename_ = "data/leveldata/dq6ds_encount_special.dat";
ExcelBinaryData dq6::level::EncountSpecial::binary_;
void* dq6::level::EncountSpecial::addr_;
dss::File::LoadSwitch dq6::level::EncountSpecial::loadSwitch_;
char dq6::level::EncountSpecial::dataRegion[80];

THUMB void dq6::level::EncountSpecial::setup()
{
    loadSwitch_ = (dss::File::LoadSwitch)levelData.getLoadType(17);
    binary_.setupHeader(filename_, loadSwitch_);
    addr_ = dataRegion;
    binary_.setup(sizeof(dataRegion));
}
