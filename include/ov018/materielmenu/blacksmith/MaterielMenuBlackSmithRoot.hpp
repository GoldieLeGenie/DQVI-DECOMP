#pragma once
#include <globaldefs.h>
#include "main/menu/MenuBase.hpp"

namespace menu {
    // DQ VI (iOS name): the blacksmith greeting, hone something? (code in ov018, instance in ov013)
    struct MaterielMenuBlackSmithRoot : MenuBase {
        char mode_;                             // 0x1C

        virtual void menuSetup();
        virtual void menuDraw();
        virtual void menuUpdate();
    };

    extern MaterielMenuBlackSmithRoot gMaterielMenuBlackSmithRoot;
}
