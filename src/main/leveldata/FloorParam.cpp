#include "main/leveldata/FloorParam.hpp"
#include "main/leveldata/LevelData.hpp"

const char* dq6::level::FloorParam::filename_ = "data/leveldata/dq6ds_floor_param.dat";
ExcelBinaryData dq6::level::FloorParam::binary_;
void* dq6::level::FloorParam::addr_;
dss::File::LoadSwitch dq6::level::FloorParam::loadSwitch_;
char dq6::level::FloorParam::dataRegion[8];

THUMB void dq6::level::FloorParam::setup()
{
    loadSwitch_ = (dss::File::LoadSwitch)levelData.getLoadType(2);
    binary_.setupHeader(filename_, loadSwitch_);
    addr_ = dataRegion;
    binary_.setup(sizeof(dataRegion));
}
