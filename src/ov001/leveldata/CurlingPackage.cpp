#include "main/leveldata/CurlingPackage.hpp"
#include "main/leveldata/LevelData.hpp"

const char* dq6::level::CurlingPackage::filename_ = "data/leveldata/dq6ds_curling_package.dat";
ExcelBinaryData dq6::level::CurlingPackage::binary_;
void* dq6::level::CurlingPackage::addr_;
dss::File::LoadSwitch dq6::level::CurlingPackage::loadSwitch_;
char dq6::level::CurlingPackage::dataRegion[0x38];

THUMB void dq6::level::CurlingPackage::setup()
{
    loadSwitch_ = (dss::File::LoadSwitch)levelData.getLoadType(107);
    binary_.setupHeader(filename_, loadSwitch_);
    addr_ = dataRegion;
    binary_.setup(sizeof(dataRegion));
    binary_.getRecord(0, addr_, filename_, loadSwitch_);
}

THUMB void dq6::level::CurlingPackage::cleanup()
{
}
