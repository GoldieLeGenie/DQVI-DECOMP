#include "main/leveldata/CameraFile.hpp"
#include "main/leveldata/LevelData.hpp"

const char* dq6::level::CameraFile::filename_ = "data/leveldata/dq6ds_camera_file.dat";
ExcelBinaryData dq6::level::CameraFile::binary_;
void* dq6::level::CameraFile::addr_;
dss::File::LoadSwitch dq6::level::CameraFile::loadSwitch_;
char dq6::level::CameraFile::dataRegion[5536];

THUMB void dq6::level::CameraFile::setup()
{
    loadSwitch_ = (dss::File::LoadSwitch)levelData.getLoadType(11);
    binary_.setupHeader(filename_, loadSwitch_);
    addr_ = dataRegion;
    binary_.setup(sizeof(dataRegion));
    binary_.getRecord(0, addr_, filename_, loadSwitch_);
}

