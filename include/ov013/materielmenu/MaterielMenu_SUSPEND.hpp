#pragma once
#include <globaldefs.h>
#include "main/menu/MenuBase.hpp"

// DQ VI (ov013): suspend save (adventure log bank 3, SAVETYPE_RESUME)
struct MaterielMenu_SUSPEND : menu::MenuBase {
    int result_;                                // 0x1C result of savebank
    int done_;                                  // 0x20

    virtual void menuSetup();
    virtual void menuExecute();
    virtual void menuDraw();
    virtual void menuUpdate();
};

extern MaterielMenu_SUSPEND gMaterielMenu_SUSPEND;
