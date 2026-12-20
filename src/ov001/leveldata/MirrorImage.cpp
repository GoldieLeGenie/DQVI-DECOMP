#include "ov001/leveldata/MirrorImage.hpp"
#include "main/leveldata/LevelData.hpp"

const char* dq6::level::MirrorImage::filename_ = "data/leveldata/dq6ds_mirror_image.dat";
ExcelBinaryData dq6::level::MirrorImage::binary_;
dss::File::LoadSwitch dq6::level::MirrorImage::loadSwitch_;
void* dq6::level::MirrorImage::addr_;

THUMB void dq6::level::MirrorImage::setup()
{
    loadSwitch_ = (dss::File::LoadSwitch)levelData.getLoadType(151);
    binary_.setupHeader(filename_, loadSwitch_);
    addr_ = binary_.setup();
    binary_.getRecord(0, addr_, filename_, loadSwitch_);
}

THUMB void dq6::level::MirrorImage::cleanup()
{
    binary_.cleanup(addr_);
}
