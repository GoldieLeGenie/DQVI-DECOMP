#include "main/leveldata/DresserMessage.hpp"
#include "main/leveldata/LevelData.hpp"

const char* dq6::level::DresserMessage::filename_ = "data/leveldata/dq6ds_dresser_message.dat";
ExcelBinaryData dq6::level::DresserMessage::binary_;
dss::File::LoadSwitch dq6::level::DresserMessage::loadSwitch_;
void* dq6::level::DresserMessage::addr_;

THUMB void dq6::level::DresserMessage::setup()
{
    loadSwitch_ = (dss::File::LoadSwitch)levelData.getLoadType(142);
    binary_.setupHeader(filename_, loadSwitch_);
    addr_ = binary_.setup();
    binary_.getRecord(0, addr_, filename_, loadSwitch_);
}

THUMB void dq6::level::DresserMessage::cleanup()
{
    binary_.cleanup(addr_);
}
