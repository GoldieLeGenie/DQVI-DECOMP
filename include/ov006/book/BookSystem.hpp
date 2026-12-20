#pragma once
#include <globaldefs.h>
#include "main/dss/Render.hpp"
#include "main/dss/Sprite2D.hpp"

namespace book {
    // DQ VI (ov006): monster encyclopedia (data/map2d/encyclopedia.tex), or the dream fortune-telling screen
    // (yumeuranai.tex) when g_MenuStatusWork.dreamBook_ is set
    struct BookSystem {
        Render render_;                         // 0x000
        MenuSprite sprite_;                  // 0x608
        short linkList_[288][2];                // 0x658 DATA/MONSTER/link_list.dat
        int openMenu_;                          // 0xAD8 open the encyclopedia menu at the next execute

        BookSystem();
        ~BookSystem();
        static BookSystem* getSingleton();
        void initialize();
        void terminate();
        void execute();
        void draw();
    };
}
