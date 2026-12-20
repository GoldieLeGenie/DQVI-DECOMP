#include "main/leveldata/LuidaMessage.hpp"
#include "main/leveldata/LevelData.hpp"

const char* dq6::level::LuidaMessage::filename_ = "data/leveldata/dq6ds_luida_message.dat";
ExcelBinaryData dq6::level::LuidaMessage::binary_;
void* dq6::level::LuidaMessage::addr_;
dss::File::LoadSwitch dq6::level::LuidaMessage::loadSwitch_;
char dq6::level::LuidaMessage::dataRegion[240];

THUMB void dq6::level::LuidaMessage::setup()
{
    loadSwitch_ = (dss::File::LoadSwitch)levelData.getLoadType(126);
    binary_.setupHeader(filename_, loadSwitch_);
    addr_ = dataRegion;
    binary_.setup(sizeof(dataRegion));
}

THUMB void dq6::level::LuidaMessage::cleanup()
{
}
