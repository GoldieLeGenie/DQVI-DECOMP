#pragma once
#include <globaldefs.h>
#include "main/leveldata/EncountTileField.hpp"

namespace btl
{
    struct EncountTile {
        int chapter_;                           // 0x00
        int tileId_;                            // 0x04

        EncountTile();
        ~EncountTile();
        void setupDungeon(int chapter, int floorIndex);
        void setupField(int chapter, int type, int land, int x, int y);
        int getTileId() const;
        static int getTileId(int floorIndex);   // DQ VI: from EncountLayout
        // DQ VI: tile maps of the world maps; type 0: field/sea up, 1: field/sea down, 3: field middle 1, 2: sea bottom
        static int getTileIdFieldUp(int x, int y);
        static int getTileIdSeaUp(int x, int y);
        static int getTileIdFieldDown(int x, int y);
        static int getTileIdSeaDown(int x, int y);
        static int getTileIdFieldMiddle1(int x, int y);
        static int getTileIdSeaBottom(int x, int y);
    };
} // namespace btl

