#pragma once
#include <globaldefs.h>
#include "main/menu/MenuBase.hpp"
#include "main/menu/CursorMoveGridLoop.hpp"

namespace menu {
    // name change shop: commands (change a name, quit) (code in ov019, instance in ov013)
    struct MaterielMenuChangeNameRoot : MenuBase {
        enum ROOT_MODE {
            MODE_START = 0,
            MODE_OPEN = 1,
            MODE_SELECT = 2,
            MODE_END = 3,
        };

        MenuItem menuItem_;                     // 0x1C
        CursorMoveGridLoop navigator_;          // 0x80
        int returned_;                          // 0x8C 1: back from the name edit (set to 0 by the window manager)
        signed char mode_;                      // 0x90 ROOT_MODE

        virtual void menuSetup();
        virtual void menuExecute();
        virtual void menuDraw();
        virtual void menuUpdate();
    };

    extern MaterielMenuChangeNameRoot gMaterielMenuChangeNameRoot;
}
