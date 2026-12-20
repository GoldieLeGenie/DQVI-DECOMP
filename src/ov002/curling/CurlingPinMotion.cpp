#include "main/leveldata/CurlingLevelData.hpp"
#include "main/leveldata/LevelData.hpp"

inline dq6::level::CurlingPinMotion* dq6::level::CurlingPinMotion::getRecord(int index) { return (CurlingPinMotion*)binary_.getRecord(index, addr_, filename_, loadSwitch_); }

const char* dq6::level::CurlingPinMotion::filename_ = "data/leveldata/dq6ds_curling_pin_motion.dat";
ExcelBinaryData dq6::level::CurlingPinMotion::binary_;
void* dq6::level::CurlingPinMotion::addr_;
dss::File::LoadSwitch dq6::level::CurlingPinMotion::loadSwitch_;
char dq6::level::CurlingPinMotion::dataRegion[sizeof(dataRegion)];

THUMB void dq6::level::CurlingPinMotion::setup()
{
    loadSwitch_ = (dss::File::LoadSwitch)levelData.getLoadType(0x6a);
    binary_.setupHeader(filename_, loadSwitch_);
    addr_ = dataRegion;
    binary_.setup(sizeof(dataRegion));
    getRecord(0);
}
