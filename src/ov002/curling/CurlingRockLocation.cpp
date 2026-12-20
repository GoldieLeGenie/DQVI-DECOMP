#include "main/leveldata/CurlingLevelData.hpp"
#include "main/leveldata/LevelData.hpp"

inline dq6::level::CurlingRockLocation* dq6::level::CurlingRockLocation::getRecord(int index) { return (CurlingRockLocation*)binary_.getRecord(index, addr_, filename_, loadSwitch_); }

const char* dq6::level::CurlingRockLocation::filename_ = "data/leveldata/dq6ds_curling_rock_location.dat";
ExcelBinaryData dq6::level::CurlingRockLocation::binary_;
void* dq6::level::CurlingRockLocation::addr_;
dss::File::LoadSwitch dq6::level::CurlingRockLocation::loadSwitch_;
char dq6::level::CurlingRockLocation::dataRegion[sizeof(dataRegion)];

THUMB void dq6::level::CurlingRockLocation::setup()
{
    loadSwitch_ = (dss::File::LoadSwitch)levelData.getLoadType(0x69);
    binary_.setupHeader(filename_, loadSwitch_);
    addr_ = dataRegion;
    binary_.setup(sizeof(dataRegion));
    getRecord(0);
}
