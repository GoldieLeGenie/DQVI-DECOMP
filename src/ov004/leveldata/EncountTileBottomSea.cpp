#include "main/leveldata/EncountTileField.hpp"

#pragma thumb on

const unsigned int dq6::level::EncountTileBottomSea::width_ = 0x10;
const unsigned int dq6::level::EncountTileBottomSea::height_ = 0x10;
const char* dq6::level::EncountTileBottomSea::filename_ = "data/leveldata/dq6ds_encount_tile_bottomsea.dat";
DataObject dq6::level::EncountTileBottomSea::data_;
unsigned char dq6::level::EncountTileBottomSea::dataRegion[260];

void dq6::level::EncountTileBottomSea::setup()
{
    data_.setup(dataRegion);
    data_.reload(filename_, 0);
    tile_ = (unsigned char*)data_.getAddr() + 4;
}

void dq6::level::EncountTileBottomSea::cleanup()
{
    data_.cleanup();
    tile_ = 0;
}
