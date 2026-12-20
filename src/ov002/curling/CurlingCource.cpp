#include "main/leveldata/CurlingLevelData.hpp"
#include "main/leveldata/LevelData.hpp"

inline dq6::level::CurlingCource* dq6::level::CurlingCource::getRecord(int index) { return (CurlingCource*)binary_.getRecord(index, addr_, filename_, loadSwitch_); }

const char* dq6::level::CurlingCource::filename_ = "data/leveldata/dq6ds_curling_cource.dat";
ExcelBinaryData dq6::level::CurlingCource::binary_;
void* dq6::level::CurlingCource::addr_;
dss::File::LoadSwitch dq6::level::CurlingCource::loadSwitch_;
char dq6::level::CurlingCource::dataRegion[sizeof(dataRegion)];

THUMB void dq6::level::CurlingCource::setup()
{
    loadSwitch_ = (dss::File::LoadSwitch)levelData.getLoadType(0x65);
    binary_.setupHeader(filename_, loadSwitch_);
    addr_ = dataRegion;
    binary_.setup(sizeof(dataRegion));
    getRecord(0);
}
