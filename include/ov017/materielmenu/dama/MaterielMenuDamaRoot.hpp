#pragma once
#include <globaldefs.h>
#include "main/menu/MenuBase.hpp"
#include "main/menu/CursorMoveGridLoop.hpp"

namespace menu {
    // Dharma temple: commands (change job, retire, quit) (code in ov017, instance in ov013)
    struct MaterielMenuDamaRoot : MenuBase {
        enum ROOT_MODE {
            MODE_START = 0,
            MODE_OPEN = 1,
            MODE_SELECT = 2,
            MODE_END = 3,
        };

        int returned_;                          // 0x1C 1: back from a job menu (set by the window manager to 0)
        signed char mode_;                      // 0x20 ROOT_MODE
        MenuItem menuItem_;                     // 0x24
        CursorMoveGridLoop navigator_;          // 0x88

        virtual void menuSetup();
        virtual void menuExecute();
        virtual void menuDraw();
        virtual void menuUpdate();
        int getMessage(int index);
    };

    extern MaterielMenuDamaRoot gMaterielMenuDamaRoot;
}
