#pragma once
#include <globaldefs.h>
#include "main/window/WorldMap.hpp"

namespace fld
{
    // DQ VI: map of the dream world (dq6ds_mwmap1a.tex), a GlobalMap with a player marker
    struct FieldRegionMap : window::WorldMap {
        MenuSprite veilSprite_;                     // 0x0A8
        MenuSprite playerMarker_;                   // 0x0F8 player marker
        int world_;                                    // 0x148 world passed to symbolDraw / getMapVeil
        int loaded_;                                   // 0x14C

        FieldRegionMap();
        ~FieldRegionMap();
        virtual void setup(const char* mapPath, const char* veilPath, int mapIndex);
        virtual void cleanup();
        virtual void draw();
        virtual void load();
        virtual void clear();
        virtual void playerMapPosition();
        virtual void setAlpha(unsigned char alpha);
        void drawVeilMap();
        void veilDraw(int x, int y, int veil);
        static dss::Vector2<int> convertMapPos(int x, int y);
    };
} // namespace fld
