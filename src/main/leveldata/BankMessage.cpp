#include "main/leveldata/BankMessage.hpp"
#include "main/leveldata/LevelData.hpp"

const char* dq6::level::BankMessage::filename_ = "data/leveldata/dq6ds_bank_message.dat";
ExcelBinaryData dq6::level::BankMessage::binary_;
void* dq6::level::BankMessage::addr_;
dss::File::LoadSwitch dq6::level::BankMessage::loadSwitch_;
char dq6::level::BankMessage::dataRegion[184];

THUMB void dq6::level::BankMessage::setup()
{
    loadSwitch_ = (dss::File::LoadSwitch)levelData.getLoadType(129);
    binary_.setupHeader(filename_, loadSwitch_);
    addr_ = dataRegion;
    binary_.setup(sizeof(dataRegion));
    binary_.getRecord(0, addr_, filename_, loadSwitch_);
}

THUMB void dq6::level::BankMessage::cleanup()
{
}
