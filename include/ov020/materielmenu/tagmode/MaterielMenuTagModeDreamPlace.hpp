#pragma once
#include <globaldefs.h>
#include "main/menu/MenuBase.hpp"
#include "main/menu/CursorMoveGridLoop.hpp"

namespace menu {
    // tag mode: choice of the place of the player's own dream (code in ov020, instance in ov013)
    struct MaterielMenuTagModeDreamPlace : MenuBase {
        MenuItem menuItem_;                     // 0x1C
        CursorMoveGridLoop navigator_;          // 0x80

        virtual void menuSetup();
        virtual void menuExecute();
        virtual void menuDraw();
        virtual void menuUpdate();
    };

    extern MaterielMenuTagModeDreamPlace gMaterielMenuTagModeDreamPlace;
}
