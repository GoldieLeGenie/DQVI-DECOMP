#include "main/leveldata/EncountTileField.hpp"

#pragma thumb on

const unsigned int dq6::level::EncountTileMiddle1::width_ = 0xc;
const unsigned int dq6::level::EncountTileMiddle1::height_ = 0xc;
const char* dq6::level::EncountTileMiddle1::filename_ = "data/leveldata/dq6ds_encount_tile_middle1.dat";
DataObject dq6::level::EncountTileMiddle1::data_;
unsigned char dq6::level::EncountTileMiddle1::dataRegion[148];

void dq6::level::EncountTileMiddle1::setup()
{
    data_.setup(dataRegion);
    data_.reload(filename_, 0);
    tile_ = (unsigned char*)data_.getAddr() + 4;
}

void dq6::level::EncountTileMiddle1::cleanup()
{
    data_.cleanup();
    tile_ = 0;
}
