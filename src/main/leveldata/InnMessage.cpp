#include "main/leveldata/InnMessage.hpp"
#include "main/leveldata/LevelData.hpp"

const char* dq6::level::InnMessage::filename_ = "data/leveldata/dq6ds_inn_message.dat";
ExcelBinaryData dq6::level::InnMessage::binary_;
void* dq6::level::InnMessage::addr_;
dss::File::LoadSwitch dq6::level::InnMessage::loadSwitch_;
char dq6::level::InnMessage::dataRegion[64];

THUMB void dq6::level::InnMessage::setup()
{
    loadSwitch_ = (dss::File::LoadSwitch)levelData.getLoadType(127);
    binary_.setupHeader(filename_, loadSwitch_);
    addr_ = dataRegion;
    binary_.setup(sizeof(dataRegion));
    binary_.getRecord(0, addr_, filename_, loadSwitch_);
}

THUMB void dq6::level::InnMessage::cleanup()
{
}
