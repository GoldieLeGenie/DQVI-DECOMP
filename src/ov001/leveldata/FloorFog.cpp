#include "ov001/leveldata/FloorFog.hpp"
#include "main/leveldata/LevelData.hpp"

const char* dq6::level::FloorFog::filename_ = "data/leveldata/dq6ds_fog_data.dat";
ExcelBinaryData dq6::level::FloorFog::binary_;
void* dq6::level::FloorFog::addr_;
dss::File::LoadSwitch dq6::level::FloorFog::loadSwitch_;
char dq6::level::FloorFog::dataRegion[0xdc];

THUMB void dq6::level::FloorFog::setup()
{
    loadSwitch_ = (dss::File::LoadSwitch)levelData.getLoadType(37);
    binary_.setupHeader(filename_, loadSwitch_);
    addr_ = dataRegion;
    binary_.setup(sizeof(dataRegion));
    binary_.getRecord(0, addr_, filename_, loadSwitch_);
}

THUMB void dq6::level::FloorFog::cleanup()
{
}
