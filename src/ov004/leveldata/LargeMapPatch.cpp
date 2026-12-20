#include "main/leveldata/LargeMapPatch.hpp"
#include "main/leveldata/LevelData.hpp"

#pragma thumb on

const char* dq6::level::LargeMapPatch::filename_ = "data/leveldata/dq6ds_largemap_patch.dat";
ExcelBinaryData dq6::level::LargeMapPatch::binary_;
void* dq6::level::LargeMapPatch::addr_;
dss::File::LoadSwitch dq6::level::LargeMapPatch::loadSwitch_;
char dq6::level::LargeMapPatch::dataRegion[0xa0];

void dq6::level::LargeMapPatch::setup()
{
    loadSwitch_ = (dss::File::LoadSwitch)levelData.getLoadType(0x2a);
    binary_.setupHeader(filename_, loadSwitch_);
    addr_ = dataRegion;
    binary_.setup(sizeof(dataRegion));
    getRecord(0);
}

void dq6::level::LargeMapPatch::cleanup()
{
}
