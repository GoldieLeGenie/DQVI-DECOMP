#include "ov001/leveldata/FloorBackColor.hpp"
#include "main/leveldata/LevelData.hpp"

const char* dq6::level::FloorBackColor::filename_ = "data/leveldata/dq6ds_back_color.dat";
ExcelBinaryData dq6::level::FloorBackColor::binary_;
void* dq6::level::FloorBackColor::addr_;
dss::File::LoadSwitch dq6::level::FloorBackColor::loadSwitch_;
char dq6::level::FloorBackColor::dataRegion[0x408];

THUMB void dq6::level::FloorBackColor::setup()
{
    loadSwitch_ = (dss::File::LoadSwitch)levelData.getLoadType(36);
    binary_.setupHeader(filename_, loadSwitch_);
    addr_ = dataRegion;
    binary_.setup(sizeof(dataRegion));
    binary_.getRecord(0, addr_, filename_, loadSwitch_);
}

THUMB void dq6::level::FloorBackColor::cleanup()
{
}
