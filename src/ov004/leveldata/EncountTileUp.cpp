#include "main/leveldata/EncountTileField.hpp"

#pragma thumb on

const unsigned int dq6::level::EncountTileUp::width_ = 0x10;
const unsigned int dq6::level::EncountTileUp::height_ = 0x10;
const char* dq6::level::EncountTileUp::filename_ = "data/leveldata/dq6ds_encount_tile_up.dat";
DataObject dq6::level::EncountTileUp::data_;
unsigned char dq6::level::EncountTileUp::dataRegion[260];

void dq6::level::EncountTileUp::setup()
{
    data_.setup(dataRegion);
    data_.reload(filename_, 0);
    tile_ = (unsigned char*)data_.getAddr() + 4;
}

void dq6::level::EncountTileUp::cleanup()
{
    data_.cleanup();
    tile_ = 0;
}
