#pragma once
#include <globaldefs.h>
#include "main/menu/MenuBase.hpp"
#include "main/menu/CursorMoveGridLoop.hpp"

namespace menu {
    // Dharma temple: choice of the member who changes or retires his job (code in ov017, instance in ov013)
    struct MaterielMenuDamaSelectChara : MenuBase {
        MenuItem menuItem_;                     // 0x1C
        CursorMoveGridLoop navigator_;          // 0x80
        int closeWindow_;                       // 0x8C 1: closing the message ends the menu
        signed char charaCount_;                // 0x90

        virtual void menuSetup();
        virtual void menuExecute();
        virtual void menuDraw();
        virtual void menuUpdate();
    };

    extern MaterielMenuDamaSelectChara gMaterielMenuDamaSelectChara;
}
