#pragma once
#include <globaldefs.h>
#include "main/menu/MenuBase.hpp"
#include "main/menu/CursorMoveGridLoop.hpp"

namespace menu {
    // best dresser contest: commands (enter, rules, ranks, prizes, quit) (code in ov020, instance in ov013)
    struct MaterielMenuContestRoot : MenuBase {
        MenuItem menuItem_;                     // 0x1C
        CursorMoveGridLoop navigator_;          // 0x80
        int returned_;                          // 0x8C 1: back from the member choice (set to 0 by the window manager)
        signed char mode_;                      // 0x90 message step

        virtual void menuSetup();
        virtual void menuExecute();
        virtual void menuDraw();
        virtual void menuUpdate();
        int getMessageNo(int index);
    };

    extern MaterielMenuContestRoot gMaterielMenuContestRoot;
}
