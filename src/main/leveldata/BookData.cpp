#include "main/leveldata/BookData.hpp"
#include "main/leveldata/LevelData.hpp"

const char* dq6::level::BookData::filename_ = "data/leveldata/dq6ds_book_data.dat";
ExcelBinaryData dq6::level::BookData::binary_;
void* dq6::level::BookData::addr_;
dss::File::LoadSwitch dq6::level::BookData::loadSwitch_;
char dq6::level::BookData::dataRegion[64];

THUMB void dq6::level::BookData::setup()
{
    loadSwitch_ = (dss::File::LoadSwitch)levelData.getLoadType(173);
    binary_.setupHeader(filename_, loadSwitch_);
    addr_ = dataRegion;
    binary_.setup(sizeof(dataRegion));
}
