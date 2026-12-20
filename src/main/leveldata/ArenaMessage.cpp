#include "main/leveldata/ArenaMessage.hpp"
#include "main/leveldata/LevelData.hpp"

const char* dq6::level::ArenaMessage::filename_ = "data/leveldata/dq6ds_arena_message.dat";
ExcelBinaryData dq6::level::ArenaMessage::binary_;
void* dq6::level::ArenaMessage::addr_;
dss::File::LoadSwitch dq6::level::ArenaMessage::loadSwitch_;
char dq6::level::ArenaMessage::dataRegion[0x140];

THUMB void dq6::level::ArenaMessage::setup()
{
    loadSwitch_ = (dss::File::LoadSwitch)levelData.getLoadType(152);
    binary_.setupHeader(filename_, loadSwitch_);
    addr_ = dataRegion;
    binary_.setup(sizeof(dataRegion));
    binary_.getRecord(0, addr_, filename_, loadSwitch_);
}

THUMB void dq6::level::ArenaMessage::cleanup()
{
}
