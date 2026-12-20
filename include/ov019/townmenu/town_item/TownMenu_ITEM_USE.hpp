#pragma once
#include <globaldefs.h>
#include "main/menu/MenuBase.hpp"
#include "main/menu/CursorMoveGridLoop.hpp"
#include "main/status/UseActionParam.hpp"

// town item menu: selection of the target of an item
// DQ VI: the item is used by action::NormalActionFlowManager
struct TownMenu_ITEM_USE : menu::MenuBase {
    menu::MenuItem menuItem_;                   // 0x01C
    CursorMoveGridLoop navigator_;              // 0x080
    status::UseActionParam useActionParam_;     // 0x08C
    int activeFukuro_;                          // 0x6EC
    int isItemEmpty_;                           // 0x6F0 the item list became empty
    int isUse_;                                 // 0x6F4 the action flow runs
    short activeItem_;                          // 0x6F8
    short itemID_;                              // 0x6FA
    char activeChara_;                          // 0x6FC

    virtual void menuSetup();
    virtual void menuExecute();
    virtual void menuDraw();
    virtual void menuUpdate();
    void setActiveChara();
    void itemUse();
};

extern TownMenu_ITEM_USE gTownMenu_ITEM_USE;
