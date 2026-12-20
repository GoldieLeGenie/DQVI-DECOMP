#include "main/leveldata/LevelData.hpp"
#include "main/leveldata/EncountTileField.hpp"
#include "main/leveldata/FieldAnaData.hpp"
#include "main/leveldata/FieldSymbolExist.hpp"
#include "main/leveldata/LargeMapPatch.hpp"

#pragma thumb on

// DQ VI: the encount tile pointers of LevelData are the tile_ of the EncountTile* loaders
void dq6::level::LevelData::setupField()
{
    ((EncountTileUp*)&encountFieldUp_)->setup();
    ((EncountTileUpSea*)&encountSeaUp_)->setup();
    ((EncountTileDown*)&encountFieldDown_)->setup();
    ((EncountTileDownSea*)&encountSeaDown_)->setup();
    ((EncountTileMiddle1*)&encountFieldMiddle1_)->setup();
    ((EncountTileBottomSea*)&encountSeaBottom_)->setup();
    FieldSymbolExist::setup();
    FieldAnaData::setup();
    LargeMapPatch::setup();
}

void dq6::level::LevelData::cleanupField()
{
    ((EncountTileUp*)&encountFieldUp_)->cleanup();
    ((EncountTileUpSea*)&encountSeaUp_)->cleanup();
    ((EncountTileDown*)&encountFieldDown_)->cleanup();
    ((EncountTileDownSea*)&encountSeaDown_)->cleanup();
    ((EncountTileMiddle1*)&encountFieldMiddle1_)->cleanup();
    ((EncountTileBottomSea*)&encountSeaBottom_)->cleanup();
    FieldSymbolExist::cleanup();
    FieldAnaData::cleanup();
    LargeMapPatch::cleanup();
}
