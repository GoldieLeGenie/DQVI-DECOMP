#pragma once
#include <globaldefs.h>
#include "main/window/ImageMap.hpp"
#include "ov004/fld/FieldSmallMap.hpp"
#include "ov004/fld/FieldRegionMap.hpp"

struct Render;

namespace fld
{
    // DQ VI: one map piece of the large map replaced by the story (dq6::level::LargeMapPatch record)
    struct FieldLargeMapPatch {
        int enable_;                            // 0x00
        int x_;                                 // 0x04 first block
        int y_;                                 // 0x08
        int width_;                             // 0x0C blocks
        int height_;                            // 0x10
        int flag_;                              // 0x14 area flag
        char path_[0x80];                       // 0x18

        FieldLargeMapPatch();
        ~FieldLargeMapPatch();
        void setup(int flag, int x, int y, int width, int height, const char* name);
        void cleanup();
        bool isEnable();
        int load(int x, int y, void* buffer);  // 1 when the block x, y was loaded from the patch
    };

    struct FieldLargeMap {
        enum { PATCH_MAX = 7 };

        Render* render_;                        // 0x000
        MenuSprite playerMarker_;            // 0x004
        MenuSprite map_;                     // 0x054
        int markerX_;                           // 0x0A4 player marker x
        int markerY_;                           // 0x0A8 player marker y
        int world_;                             // 0x0AC 0: real world (ulargemap), else dream world (dlargemap)
        FieldLargeMapPatch patch_[PATCH_MAX];   // 0x0B0
        int loaded_;                            // 0x4D8

        FieldLargeMap();
        ~FieldLargeMap();
        void setup(Render* render);
        void setup(int world);
        void cleanup();
        void setupPatch();                      // read the patches of the world from LargeMapPatch
        int loadEventBlock(int x, int y, void* buffer);   // load the map piece changed by the story
        void buildMapTexture(int x, int y);    // build the map texture around the block x, y
        void buildPlayerMap();                // build the map around the player
        void setAlpha(unsigned char alpha);
        void updatePlayerMarker();                // update the player marker
    };

    struct FieldImageMap : window::ImageMap {
        Render* render_;                        // 0x004
        FieldLargeMap largeMap_;                // 0x008
        FieldSmallMap smallMap_;                // 0x4E4
        FieldRegionMap regionMap_;              // 0x634
        window::WorldMap* worldMap_;            // 0x784
        int unused_788;                            // 0x788
        int frame_;                             // 0x78C
        int map2d_;                             // 0x790
        char mapPath_[0x80];                    // 0x794
        char veilPath_[0x80];                   // 0x814

        FieldImageMap();
        ~FieldImageMap();
        void setup(Render* render);
        virtual int open();                     // DQ VI: returns int like window::ImageMap::open
        virtual void close();
        virtual bool isOpen();
        virtual bool isClose();
        virtual void cleanup();
        void execute();
        void draw();
        void reload();
        void closeLargeMap();
        void closeSmallMap();
        void openShopMap();
    };
} // namespace fld
