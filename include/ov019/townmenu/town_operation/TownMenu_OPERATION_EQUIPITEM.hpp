#pragma once
#include <globaldefs.h>
#include "main/menu/MenuBase.hpp"
#include "main/menu/CursorMoveGridLoop.hpp"

// town misc menu: equipment, selection of the item of each equipment type
struct TownMenu_OPERATION_EQUIPITEM : menu::MenuBase {
    int curseSound_;                            // 0x1C DQ VI: 1 while the jingle of a cursed equipment plays
    short itemPosList_[12];                     // 0x20
    char itemCount_;                            // 0x38
    char itemType_;                             // 0x39
    menu::MenuItem itemItem_;                   // 0x3C
    menu::MenuItem removeItem_;                 // 0xA0
    CursorMoveGridLoop itemNavigator_;       // 0x104
    CursorMoveGridLoop removeNavigator_;     // 0x110

    virtual void menuSetup();
    virtual void menuExecute();
    virtual void menuDraw();
    virtual void menuUpdate();
    void setItemTypeList();
    void setEquip();
};

extern TownMenu_OPERATION_EQUIPITEM gTownMenu_OPERATION_EQUIPITEM;
