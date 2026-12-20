#include "main/leveldata/FieldSymbolExist.hpp"
#include "main/leveldata/LevelData.hpp"

#pragma thumb on

const char* dq6::level::FieldSymbolExist::filename_ = "data/leveldata/dq6ds_field_symbol_exist.dat";
ExcelBinaryData dq6::level::FieldSymbolExist::binary_;
void* dq6::level::FieldSymbolExist::addr_;
dss::File::LoadSwitch dq6::level::FieldSymbolExist::loadSwitch_;
char dq6::level::FieldSymbolExist::dataRegion[0xb4];

void dq6::level::FieldSymbolExist::setup()
{
    loadSwitch_ = (dss::File::LoadSwitch)levelData.getLoadType(0x30);
    binary_.setupHeader(filename_, loadSwitch_);
    addr_ = dataRegion;
    binary_.setup(sizeof(dataRegion));
    getRecord(0);
}

void dq6::level::FieldSymbolExist::cleanup()
{
}
