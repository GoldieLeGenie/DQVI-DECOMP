#pragma once
#include <globaldefs.h>
#include "main/menu/MenuBase.hpp"
#include "main/menu/CursorMoveGridLoop.hpp"

// DQ VI (ov013): choice list opened by the scripts; the chosen line sets its global flag
// (g_MenuStatusWork.choiceFlag_) and removes the others
struct MaterielMenu_CHOICE : menu::MenuBase {
    menu::MenuItem menuItem_;                   // 0x1C
    CursorMoveGridLoop cursor_;                 // 0x80
    int started_;                               // 0x8C
    int waitMessage_;                           // 0x90 the question is shown first
    signed char type_;                          // 0x94 g_MenuStatusWork.choiceType_
    signed char count_;                         // 0x95

    virtual void menuSetup();
    virtual void menuExecute();
    virtual void menuDraw();
    virtual void menuUpdate();
};

extern MaterielMenu_CHOICE gMaterielMenu_CHOICE;

void drawScriptChoice();                        // ov013
