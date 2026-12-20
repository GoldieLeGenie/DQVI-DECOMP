#pragma once
#include <globaldefs.h>
#include "main/menu/MenuBase.hpp"
#include "main/menu/CursorMoveGridLoop.hpp"

namespace menu {
    // DQ VI: the blacksmith item list of the chosen member or of the bag (code in ov018, instance in ov013)
    struct MaterielMenuBlackSmithSelectItem : MenuBase {
        MenuItem menuItem_;                     // 0x1C
        CursorMoveGridLoop navigator_;          // 0x80

        virtual void menuSetup();
        virtual void menuExecute();
        virtual void menuDraw();
        virtual void menuUpdate();
    };

    extern MaterielMenuBlackSmithSelectItem gMaterielMenuBlackSmithSelectItem;
}
