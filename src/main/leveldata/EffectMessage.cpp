#include "main/leveldata/EffectMessage.hpp"
#include "main/leveldata/LevelData.hpp"

inline dq6::level::EffectMessage* dq6::level::EffectMessage::getRecord(int index)
{
    return (EffectMessage*)binary_.getRecord(index, addr_, filename_, loadSwitch_);
}

const char* dq6::level::EffectMessage::filename_ = "data/leveldata/dq6ds_effect_message.dat";
ExcelBinaryData dq6::level::EffectMessage::binary_;
void* dq6::level::EffectMessage::addr_;
dss::File::LoadSwitch dq6::level::EffectMessage::loadSwitch_;
char dq6::level::EffectMessage::dataRegion[2336];

THUMB void dq6::level::EffectMessage::setup()
{
    loadSwitch_ = (dss::File::LoadSwitch)levelData.getLoadType(7);
    binary_.setupHeader(filename_, loadSwitch_);
    addr_ = dataRegion;
    binary_.setup(sizeof(dataRegion));
    getRecord(0);
}
