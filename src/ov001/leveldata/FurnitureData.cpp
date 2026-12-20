#include "ov001/leveldata/FurnitureData.hpp"
#include "main/leveldata/LevelData.hpp"

const char* dq6::level::FurnitureData::filename_ = "data/leveldata/dq6ds_furniture_data.dat";
ExcelBinaryData dq6::level::FurnitureData::binary_;
void* dq6::level::FurnitureData::addr_;
dss::File::LoadSwitch dq6::level::FurnitureData::loadSwitch_;
char dq6::level::FurnitureData::dataRegion[0xc8];

THUMB void dq6::level::FurnitureData::setup()
{
    loadSwitch_ = (dss::File::LoadSwitch)levelData.getLoadType(181);
    binary_.setupHeader(filename_, loadSwitch_);
    addr_ = dataRegion;
    binary_.setup(sizeof(dataRegion));
}

THUMB void dq6::level::FurnitureData::cleanup()
{
}
