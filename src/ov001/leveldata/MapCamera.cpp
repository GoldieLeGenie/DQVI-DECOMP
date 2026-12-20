#include "main/leveldata/MapCamera.hpp"
#include "main/leveldata/LevelData.hpp"

const char* dq6::level::MapCamera::filename_ = "data/leveldata/dq6ds_map_camera.dat";
ExcelBinaryData dq6::level::MapCamera::binary_;
void* dq6::level::MapCamera::addr_;
dss::File::LoadSwitch dq6::level::MapCamera::loadSwitch_;
char dq6::level::MapCamera::dataRegion[0x64c];

THUMB void dq6::level::MapCamera::setup()
{
    loadSwitch_ = (dss::File::LoadSwitch)levelData.getLoadType(45);
    binary_.setupHeader(filename_, loadSwitch_);
    addr_ = dataRegion;
    binary_.setup(sizeof(dataRegion));
    binary_.getRecord(0, addr_, filename_, loadSwitch_);
}

THUMB void dq6::level::MapCamera::cleanup()
{
}
