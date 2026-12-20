#pragma once
#include <globaldefs.h>
#include "main/menu/MenuBase.hpp"
#include "main/menu/CursorMoveGridLoop.hpp"

// DQ VI (ov006, instance in ov013): dream fortune-telling, look at the received dreams, enter the dream or leave
struct MaterielMenu_DREAM_ROOT : menu::MenuBase {
    menu::MenuItem menuItem_;                   // 0x1C
    CursorMoveGridLoop navigator_;              // 0x80
    int first_;                                 // 0x8C the greeting is shown first

    virtual void menuSetup();
    virtual void menuExecute();
    virtual void menuDraw();
    virtual void menuUpdate();
    void setMenuItem();
};

extern MaterielMenu_DREAM_ROOT gMaterielMenu_DREAM_ROOT;
