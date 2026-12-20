#include "main/leveldata/FieldSymbol.hpp"
#include "main/leveldata/LevelData.hpp"

inline dq6::level::FieldSymbol* dq6::level::FieldSymbol::getRecord(int index)
{
    return (FieldSymbol*)binary_.getRecord(index, addr_, filename_, loadSwitch_);
}

const char* dq6::level::FieldSymbol::filename_ = "data/leveldata/dq6ds_field_symbol.dat";
ExcelBinaryData dq6::level::FieldSymbol::binary_;
void* dq6::level::FieldSymbol::addr_;
dss::File::LoadSwitch dq6::level::FieldSymbol::loadSwitch_;
char dq6::level::FieldSymbol::dataRegion[4592];

THUMB void dq6::level::FieldSymbol::setup()
{
    loadSwitch_ = (dss::File::LoadSwitch)levelData.getLoadType(183);
    binary_.setupHeader(filename_, loadSwitch_);
    addr_ = dataRegion;
    binary_.setup(sizeof(dataRegion));
    getRecord(0);
}
