#include "main/leveldata/CharaData.hpp"
#include "main/leveldata/LevelData.hpp"

const char* dq6::level::CharaData::filename_ = "data/leveldata/dq6ds_chara_data.dat";
ExcelBinaryData dq6::level::CharaData::binary_;
void* dq6::level::CharaData::addr_;
dss::File::LoadSwitch dq6::level::CharaData::loadSwitch_;
char dq6::level::CharaData::dataRegion[3104];

THUMB void dq6::level::CharaData::setup()
{
    loadSwitch_ = (dss::File::LoadSwitch)levelData.getLoadType(25);
    binary_.setupHeader(filename_, loadSwitch_);
    addr_ = dataRegion;
    binary_.setup(sizeof(dataRegion));
    binary_.getRecord(0, addr_, filename_, loadSwitch_);
}
