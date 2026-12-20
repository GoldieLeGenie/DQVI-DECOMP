#pragma once
#include <globaldefs.h>
#include "main/menu/MenuBase.hpp"
#include "main/menu/CursorMoveGridLoop.hpp"

namespace menu {
    // casino prize exchange: the prize list (code in ov018, instance in ov013)
    struct MaterielMenuChangeGiftSelectItem : MenuBase {
        enum SELECTITEM_MODE {
            SELECTITEM_NOT_ENOUGH = 0,
            SELECTITEM_CHOSEN = 1,
            SELECTITEM_NORMAL = 2,
        };

        MenuItem menuItem_;                     // 0x1C
        CursorMoveGridLoop navigator_;          // 0x80
        signed char itemCount_;                 // 0x8C
        signed char mode_;                      // 0x8D

        virtual void menuSetup();
        virtual void menuExecute();
        virtual void menuDraw();
        virtual void menuUpdate();
        void checkAmount();
        void cancelChange();
    };

    extern MaterielMenuChangeGiftSelectItem gMaterielMenuChangeGiftSelectItem;
}
