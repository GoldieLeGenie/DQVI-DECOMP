#pragma once
#include <globaldefs.h>
#include "main/menu/MenuBase.hpp"
#include "main/menu/CursorMoveGridLoop.hpp"

namespace menu {
    // casino prize exchange: choose who receives the prize (code in ov018, instance in ov013)
    struct MaterielMenuChangeGiftSelectChara : MenuBase {
        MenuItem menuItem_;                     // 0x1C
        CursorMoveGridLoop navigator_;          // 0x80
        signed char charaCount_;                // 0x8C party members + the bag

        virtual void menuSetup();
        virtual void menuExecute();
        virtual void menuDraw();
        virtual void menuUpdate();
        void cancelChange();
    };

    extern MaterielMenuChangeGiftSelectChara gMaterielMenuChangeGiftSelectChara;
}
