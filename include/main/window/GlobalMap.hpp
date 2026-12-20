#pragma once
#include <globaldefs.h>
#include "main/window/WorldMap.hpp"

namespace window {
    /* vtable 0x020942c4 */
    class GlobalMap : public WorldMap {
    public:
        MenuSprite veilSprite_;                       // 0xA8 veil sprite
        int mapIndex_;                                   // 0xF8 DQ VI: the world (StageInfo::getMapVeil, symbolDraw)
        int loaded_;                                     // 0xFC DQ VI: set by setup, cleared by cleanup

        GlobalMap();
        ~GlobalMap();
        virtual void setup(const char* mapPath, const char* veilPath, int mapIndex);
        virtual void cleanup();
        virtual void draw();
        virtual void load();
        virtual void clear();
        virtual void playerMapPosition();
        virtual void setAlpha(unsigned char alpha);
        void drawVeilMap();
        void veilDraw(int x, int y, bool veil);
        static dss::Vector2<int> convertMapPos(int x, int y);
    };
}
