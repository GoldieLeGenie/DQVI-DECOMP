#pragma ipa file
#include "main/btl/EncountTile.hpp"
#include "main/leveldata/LevelData.hpp"
#include "main/leveldata/EncountLayout.hpp"

THUMB btl::EncountTile::EncountTile()
{
}

THUMB btl::EncountTile::~EncountTile()
{
}

THUMB void btl::EncountTile::setupDungeon(int chapter, int floorIndex)
{
    chapter_ = chapter;
    tileId_ = getTileId(floorIndex);
    if (tileId_ == 0) {
        tileId_ = getTileId(floorIndex);
    }
}

THUMB void btl::EncountTile::setupField(int chapter, int type, int land, int x, int y)
{
    chapter_ = chapter;
    if (type == 0) {
        tileId_ = getTileIdFieldUp(x, y);
        if (land == 0) {
            tileId_ = getTileIdSeaUp(x, y);
        }
    }
    if (type == 1) {
        tileId_ = getTileIdFieldDown(x, y);
        if (land == 0) {
            tileId_ = getTileIdSeaDown(x, y);
        }
    }
    if (type == 3) {
        tileId_ = getTileIdFieldMiddle1(x, y);
    }
    if (type == 2) {
        tileId_ = getTileIdSeaBottom(x, y);
    }
}

THUMB int btl::EncountTile::getTileId(int floorIndex)
{
    for (unsigned int i = 0; i < dq6::level::EncountLayout::binary_.record_; i++) {
        dq6::level::EncountLayout* layout = (dq6::level::EncountLayout*)dq6::level::EncountLayout::binary_.getRecord(
            i, dq6::level::EncountLayout::addr_, dq6::level::EncountLayout::filename_, dq6::level::EncountLayout::loadSwitch_);
        if (floorIndex == layout->floorNum) {
            return layout->tileID;
        }
    }
    return 0;
}

THUMB int btl::EncountTile::getTileIdFieldUp(int x, int y)
{
    return dq6::level::levelData.encountFieldUp_[x + y * dq6::level::EncountTileUp::width_];
}

THUMB int btl::EncountTile::getTileIdSeaUp(int x, int y)
{
    return dq6::level::levelData.encountSeaUp_[x + y * dq6::level::EncountTileUpSea::width_];
}

THUMB int btl::EncountTile::getTileIdFieldDown(int x, int y)
{
    return dq6::level::levelData.encountFieldDown_[x + y * dq6::level::EncountTileDown::width_];
}

THUMB int btl::EncountTile::getTileIdSeaDown(int x, int y)
{
    return dq6::level::levelData.encountSeaDown_[x + y * dq6::level::EncountTileDownSea::width_];
}

THUMB int btl::EncountTile::getTileIdFieldMiddle1(int x, int y)
{
    return dq6::level::levelData.encountFieldMiddle1_[x + y * dq6::level::EncountTileMiddle1::width_];
}

THUMB int btl::EncountTile::getTileIdSeaBottom(int x, int y)
{
    return dq6::level::levelData.encountSeaBottom_[x + y * dq6::level::EncountTileBottomSea::width_];
}
