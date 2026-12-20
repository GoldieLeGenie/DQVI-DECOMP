#include "main/leveldata/EncountTileField.hpp"

#pragma thumb on

const unsigned int dq6::level::EncountTileDown::width_ = 0x10;
const unsigned int dq6::level::EncountTileDown::height_ = 0x10;
const char* dq6::level::EncountTileDown::filename_ = "data/leveldata/dq6ds_encount_tile_down.dat";
DataObject dq6::level::EncountTileDown::data_;
unsigned char dq6::level::EncountTileDown::dataRegion[260];

void dq6::level::EncountTileDown::setup()
{
    data_.setup(dataRegion);
    data_.reload(filename_, 0);
    tile_ = (unsigned char*)data_.getAddr() + 4;
}

void dq6::level::EncountTileDown::cleanup()
{
    data_.cleanup();
    tile_ = 0;
}
