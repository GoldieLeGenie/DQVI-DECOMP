#include "main/leveldata/FieldAnaData.hpp"
#include "main/leveldata/LevelData.hpp"

#pragma thumb on

const char* dq6::level::FieldAnaData::filename_ = "data/leveldata/dq6ds_field_ana_data.dat";
ExcelBinaryData dq6::level::FieldAnaData::binary_;
dss::File::LoadSwitch dq6::level::FieldAnaData::loadSwitch_;
void* dq6::level::FieldAnaData::addr_;

void dq6::level::FieldAnaData::setup()
{
    loadSwitch_ = (dss::File::LoadSwitch)levelData.getLoadType(0x31);
    binary_.setupHeader(filename_, loadSwitch_);
    addr_ = binary_.setup();
    getRecord(0);
}

void dq6::level::FieldAnaData::cleanup()
{
    binary_.cleanup(addr_);
}
