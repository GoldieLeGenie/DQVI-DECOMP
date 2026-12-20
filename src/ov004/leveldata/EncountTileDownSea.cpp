#include "main/leveldata/EncountTileField.hpp"

#pragma thumb on

const unsigned int dq6::level::EncountTileDownSea::width_ = 0x10;
const unsigned int dq6::level::EncountTileDownSea::height_ = 0x10;
const char* dq6::level::EncountTileDownSea::filename_ = "data/leveldata/dq6ds_encount_tile_downsea.dat";
DataObject dq6::level::EncountTileDownSea::data_;
unsigned char dq6::level::EncountTileDownSea::dataRegion[260];

void dq6::level::EncountTileDownSea::setup()
{
    data_.setup(dataRegion);
    data_.reload(filename_, 0);
    tile_ = (unsigned char*)data_.getAddr() + 4;
}

void dq6::level::EncountTileDownSea::cleanup()
{
    data_.cleanup();
    tile_ = 0;
}
