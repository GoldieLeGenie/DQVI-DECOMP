#pragma once
#include <globaldefs.h>
#include "main/window/GlobalMap.hpp"

namespace fld
{
    // DQ VI: map of the real and dream overworlds (dq6ds_uwmap1?.tex, dq6ds_dwmap1a.tex)
    struct FieldSmallMap : window::GlobalMap {
        MenuSprite playerMarker_;                   // 0x100 player marker

        FieldSmallMap();
        ~FieldSmallMap();
        virtual void setup(const char* mapPath, const char* veilPath, int mapIndex);
        virtual void cleanup();
        virtual void draw();
        virtual void load();
        virtual void clear();
        virtual void playerMapPosition();
        virtual void setAlpha(unsigned char alpha);
    };
} // namespace fld
