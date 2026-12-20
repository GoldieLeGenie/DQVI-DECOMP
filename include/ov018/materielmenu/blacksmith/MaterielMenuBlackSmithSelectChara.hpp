#pragma once
#include <globaldefs.h>
#include "main/menu/MenuBase.hpp"
#include "main/menu/CursorMoveGridLoop.hpp"

namespace menu {
    // DQ VI (iOS name): the blacksmith asks whose item (or the bag) to hone (code in ov018, instance in ov013)
    struct MaterielMenuBlackSmithSelectChara : MenuBase {
        MenuItem menuItem_;                     // 0x1C
        CursorMoveGridLoop navigator_;          // 0x80
        int selectItem_;                        // 0x8C 1: go on to the item list
        int closeWindow_;                       // 0x90 1: close the window after the message
        char charaCount_;                       // 0x94

        virtual void menuSetup();
        virtual void menuExecute();
        virtual void menuDraw();
        virtual void menuUpdate();
    };

    extern MaterielMenuBlackSmithSelectChara gMaterielMenuBlackSmithSelectChara;
}
