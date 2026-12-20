#pragma once
#include <globaldefs.h>
#include "main/menu/MenuBase.hpp"
#include "main/menu/CursorMoveGridLoop.hpp"

// DQ VI (ov006, instance in ov013): dream fortune-telling, the received dreams (6x2 icons); the chosen one is
// entered (g_MenuStatusWork.dreamIndex_)
struct MaterielMenu_DREAM_LIST : menu::MenuBase {
    menu::MenuItem menuItem_;                   // 0x1C
    CursorMoveGridLoop navigator_;              // 0x80
    int first_;                                 // 0x8C the greeting is shown first
    signed char count_;                         // 0x90 received dreams

    virtual void menuSetup();
    virtual void menuExecute();
    virtual void menuDraw();
    virtual void menuUpdate();
    void setMenuItem();
};

extern MaterielMenu_DREAM_LIST gMaterielMenu_DREAM_LIST;
