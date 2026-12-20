#include "main/leveldata/EncountLayout.hpp"
#include "main/leveldata/LevelData.hpp"

inline dq6::level::EncountLayout* dq6::level::EncountLayout::getRecord(int index)
{
    return (EncountLayout*)binary_.getRecord(index, addr_, filename_, loadSwitch_);
}

const char* dq6::level::EncountLayout::filename_ = "data/leveldata/dq6ds_encount_layout.dat";
ExcelBinaryData dq6::level::EncountLayout::binary_;
void* dq6::level::EncountLayout::addr_;
dss::File::LoadSwitch dq6::level::EncountLayout::loadSwitch_;
char dq6::level::EncountLayout::dataRegion[928];

THUMB void dq6::level::EncountLayout::setup()
{
    loadSwitch_ = (dss::File::LoadSwitch)levelData.getLoadType(16);
    binary_.setupHeader(filename_, loadSwitch_);
    addr_ = dataRegion;
    binary_.setup(sizeof(dataRegion));
    getRecord(0);
}
