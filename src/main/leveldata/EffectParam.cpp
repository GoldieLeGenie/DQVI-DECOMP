#include "main/leveldata/EffectParam.hpp"
#include "main/leveldata/LevelData.hpp"

inline dq6::level::EffectParam* dq6::level::EffectParam::getRecord(int index)
{
    return (EffectParam*)binary_.getRecord(index, addr_, filename_, loadSwitch_);
}

const char* dq6::level::EffectParam::filename_ = "data/leveldata/dq6ds_effect_param.dat";
ExcelBinaryData dq6::level::EffectParam::binary_;
dss::File::LoadSwitch dq6::level::EffectParam::loadSwitch_;
void* dq6::level::EffectParam::addr_;

THUMB void dq6::level::EffectParam::setup()
{
    loadSwitch_ = (dss::File::LoadSwitch)levelData.getLoadType(9);
    binary_.setupHeader(filename_, loadSwitch_);
    addr_ = binary_.setup();
    getRecord(0);
}

THUMB void dq6::level::EffectParam::cleanup()
{
    binary_.cleanup(addr_);
}
