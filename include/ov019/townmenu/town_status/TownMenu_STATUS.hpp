#pragma once
#include <globaldefs.h>
#include "main/menu/MenuBase.hpp"
#include "main/menu/CursorMoveGridLoop.hpp"

// town status menu
struct TownMenu_STATUS : menu::MenuBase {
    menu::MenuItem menuItem_;                   // 0x1C
    CursorMoveGridLoop navigator_;              // 0x80
    char playMinute_;                           // 0x8C DQ VI: minutes of the play time shown on the money page
    char mode_;                                 // 0x8D displayed page

    virtual void menuSetup();
    virtual void menuExecute();
    virtual void menuDraw();
    virtual void menuUpdate();
};

extern TownMenu_STATUS gTownMenu_STATUS;

int getRootMenuKind(int index);                // status icon of a tactics
int getRootMenuName(int index);                // name of a tactics
int getItemCommandNameList(int* list, int type);
int getOperationName(int index);
int getEquipTypeName(int type);
