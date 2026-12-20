#include "main/leveldata/EncountTileField.hpp"

#pragma thumb on

const unsigned int dq6::level::EncountTileUpSea::width_ = 0x10;
const unsigned int dq6::level::EncountTileUpSea::height_ = 0x10;
const char* dq6::level::EncountTileUpSea::filename_ = "data/leveldata/dq6ds_encount_tile_upsea.dat";
DataObject dq6::level::EncountTileUpSea::data_;
unsigned char dq6::level::EncountTileUpSea::dataRegion[260];

void dq6::level::EncountTileUpSea::setup()
{
    data_.setup(dataRegion);
    data_.reload(filename_, 0);
    tile_ = (unsigned char*)data_.getAddr() + 4;
}

void dq6::level::EncountTileUpSea::cleanup()
{
    data_.cleanup();
    tile_ = 0;
}
