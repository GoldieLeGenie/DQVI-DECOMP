#include "main/leveldata/EncountData.hpp"
#include "main/leveldata/LevelData.hpp"

const char* dq6::level::EncountData::filename_ = "data/leveldata/dq6ds_encount_data.dat";
ExcelBinaryData dq6::level::EncountData::binary_;
void* dq6::level::EncountData::addr_;
dss::File::LoadSwitch dq6::level::EncountData::loadSwitch_;
char dq6::level::EncountData::dataRegion[280];

THUMB void dq6::level::EncountData::setup()
{
    loadSwitch_ = (dss::File::LoadSwitch)levelData.getLoadType(15);
    binary_.setupHeader(filename_, loadSwitch_);
    addr_ = dataRegion;
    binary_.setup(sizeof(dataRegion));
}
