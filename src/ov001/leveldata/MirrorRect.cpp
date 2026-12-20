#include "ov001/leveldata/MirrorRect.hpp"
#include "main/leveldata/LevelData.hpp"

const char* dq6::level::MirrorRect::filename_ = "data/leveldata/dq6ds_mirror_rect.dat";
ExcelBinaryData dq6::level::MirrorRect::binary_;
dss::File::LoadSwitch dq6::level::MirrorRect::loadSwitch_;
void* dq6::level::MirrorRect::addr_;

THUMB void dq6::level::MirrorRect::setup()
{
    loadSwitch_ = (dss::File::LoadSwitch)levelData.getLoadType(150);
    binary_.setupHeader(filename_, loadSwitch_);
    addr_ = binary_.setup();
    binary_.getRecord(0, addr_, filename_, loadSwitch_);
}

THUMB void dq6::level::MirrorRect::cleanup()
{
    binary_.cleanup(addr_);
}
