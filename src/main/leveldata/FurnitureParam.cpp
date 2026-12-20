#include "main/leveldata/FurnitureParam.hpp"
#include "main/leveldata/LevelData.hpp"

const char* dq6::level::FurnitureParam::filename_ = "data/leveldata/dq6ds_furniture_param.dat";
ExcelBinaryData dq6::level::FurnitureParam::binary_;
void* dq6::level::FurnitureParam::addr_;
dss::File::LoadSwitch dq6::level::FurnitureParam::loadSwitch_;
char dq6::level::FurnitureParam::dataRegion[1736];

THUMB void dq6::level::FurnitureParam::setup()
{
    loadSwitch_ = (dss::File::LoadSwitch)levelData.getLoadType(182);
    binary_.setupHeader(filename_, loadSwitch_);
    addr_ = dataRegion;
    binary_.setup(sizeof(dataRegion));
    binary_.getRecord(0, addr_, filename_, loadSwitch_);
}

