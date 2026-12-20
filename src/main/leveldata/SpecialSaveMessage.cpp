#include "main/leveldata/SpecialSaveMessage.hpp"
#include "main/leveldata/LevelData.hpp"

const char* dq6::level::SpecialSaveMessage::filename_ = "data/leveldata/dq6ds_special_save_message.dat";
ExcelBinaryData dq6::level::SpecialSaveMessage::binary_;
void* dq6::level::SpecialSaveMessage::addr_;
dss::File::LoadSwitch dq6::level::SpecialSaveMessage::loadSwitch_;
char dq6::level::SpecialSaveMessage::dataRegion[0xc8];

THUMB void dq6::level::SpecialSaveMessage::setup()
{
    loadSwitch_ = (dss::File::LoadSwitch)levelData.getLoadType(148);
    binary_.setupHeader(filename_, loadSwitch_);
    addr_ = dataRegion;
    binary_.setup(sizeof(dataRegion));
    binary_.getRecord(0, addr_, filename_, loadSwitch_);
}

THUMB void dq6::level::SpecialSaveMessage::cleanup()
{
}
