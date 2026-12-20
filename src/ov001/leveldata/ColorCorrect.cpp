#include "main/leveldata/ColorCorrect.hpp"
#include "main/leveldata/LevelData.hpp"

const char* dq6::level::ColorCorrect::filename_ = "data/leveldata/dq6ds_color_correct.dat";
ExcelBinaryData dq6::level::ColorCorrect::binary_;
void* dq6::level::ColorCorrect::addr_;
dss::File::LoadSwitch dq6::level::ColorCorrect::loadSwitch_;
char dq6::level::ColorCorrect::dataRegion[0x1880];

THUMB void dq6::level::ColorCorrect::setup()
{
    loadSwitch_ = (dss::File::LoadSwitch)levelData.getLoadType(38);
    binary_.setupHeader(filename_, loadSwitch_);
    addr_ = dataRegion;
    binary_.setup(sizeof(dataRegion));
    binary_.getRecord(0, addr_, filename_, loadSwitch_);
}

THUMB void dq6::level::ColorCorrect::cleanup()
{
}
