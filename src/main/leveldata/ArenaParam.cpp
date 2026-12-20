#include "main/leveldata/ArenaParam.hpp"
#include "main/leveldata/LevelData.hpp"

const char* dq6::level::ArenaParam::filename_ = "data/leveldata/dq6ds_arena_param.dat";
ExcelBinaryData dq6::level::ArenaParam::binary_;
void* dq6::level::ArenaParam::addr_;
dss::File::LoadSwitch dq6::level::ArenaParam::loadSwitch_;
char dq6::level::ArenaParam::dataRegion[0x90];

THUMB void dq6::level::ArenaParam::setup()
{
    loadSwitch_ = (dss::File::LoadSwitch)levelData.getLoadType(153);
    binary_.setupHeader(filename_, loadSwitch_);
    addr_ = dataRegion;
    binary_.setup(sizeof(dataRegion));
    binary_.getRecord(0, addr_, filename_, loadSwitch_);
}

THUMB void dq6::level::ArenaParam::cleanup()
{
}
