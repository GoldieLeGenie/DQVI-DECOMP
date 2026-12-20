#pragma once
#include <globaldefs.h>
#include "main/menu/MenuBase.hpp"
#include "main/menu/CursorMoveGridLoop.hpp"

// DQ VI (ov013): Luida's place, swap a party member with the one waiting at the bar
// (g_MenuStatusWork.azukePlayer_ = the waiting member, bytes_ = the list shown)
struct MaterielMenu_RUIDA : menu::MenuBase {
    menu::MenuItem menuItem_;                   // 0x1C
    CursorMoveGridLoop cursor_;                 // 0x80
    int done_;                                  // 0x8C the swap was made
    signed char count_;                         // 0x90

    virtual void menuSetup();
    virtual void menuExecute();
    virtual void menuDraw();
    virtual void menuUpdate();
};

extern MaterielMenu_RUIDA gMaterielMenu_RUIDA;
