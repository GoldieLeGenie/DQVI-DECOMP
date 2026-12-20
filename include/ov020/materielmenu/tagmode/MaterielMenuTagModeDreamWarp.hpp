#pragma once
#include <globaldefs.h>
#include "main/menu/MenuBase.hpp"
#include "main/menu/CursorMoveGridLoop.hpp"

namespace menu {
    // tag mode: warp to the place of a dream (code in ov020, instance in ov013)
    struct MaterielMenuTagModeDreamWarp : MenuBase {
        MenuItem menuItem_;                     // 0x1C
        CursorMoveGridLoop navigator_;          // 0x80

        virtual void menuSetup();
        virtual void menuExecute();
        virtual void menuDraw();
        virtual void menuUpdate();
    };

    extern MaterielMenuTagModeDreamWarp gMaterielMenuTagModeDreamWarp;
}
