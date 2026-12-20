#pragma once
#include <globaldefs.h>
#include "main/menu/MenuBase.hpp"
#include "main/menu/CursorMoveGridLoop.hpp"

// town item menu: command selection for an item (use, give, throw, equip, show)
struct TownMenuItemSelectCommand : menu::MenuBase {
    int curseSound_;                            // 0x1C DQ VI: 1 while the jingle of a cursed equipment plays
    short itemID_;                              // 0x20
    short activeChara_;                         // 0x22
    char commandFlag_;                          // 0x24
    char throwType_;                            // 0x25 step of the throw away messages
    menu::MenuItem menuItem_;                   // 0x28
    CursorMoveGridLoop navigator_;              // 0x8C

    virtual void menuSetup();
    virtual void menuExecute();
    virtual void menuDraw();
    virtual void menuUpdate();
    void judgeUseItem();
    void judgeEquipItem();
    void setItemShowAction();
    void judgeThrowItem();
    int getCommandCount();
    void closeMenuCheck();
};

extern TownMenuItemSelectCommand gTownMenuItemSelectCommand;
