#include "main/leveldata/EffectColorParam.hpp"
#include "main/leveldata/LevelData.hpp"

inline dq6::level::EffectColorParam* dq6::level::EffectColorParam::getRecord(int index)
{
    return (EffectColorParam*)binary_.getRecord(index, addr_, filename_, loadSwitch_);
}

const char* dq6::level::EffectColorParam::filename_ = "data/leveldata/dq6ds_effect_color.dat";
ExcelBinaryData dq6::level::EffectColorParam::binary_;
void* dq6::level::EffectColorParam::addr_;
dss::File::LoadSwitch dq6::level::EffectColorParam::loadSwitch_;
char dq6::level::EffectColorParam::dataRegion[5312];

THUMB void dq6::level::EffectColorParam::setup()
{
    loadSwitch_ = (dss::File::LoadSwitch)levelData.getLoadType(10);
    binary_.setupHeader(filename_, loadSwitch_);
    addr_ = dataRegion;
    binary_.setup(sizeof(dataRegion));
    getRecord(0);
}
