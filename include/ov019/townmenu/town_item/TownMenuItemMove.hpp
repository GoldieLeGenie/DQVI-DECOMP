#pragma once
#include <globaldefs.h>
#include "main/menu/MenuBase.hpp"
#include "main/menu/CursorMoveGridLoop.hpp"
#include "main/status/UseActionParam.hpp"

// DQ VI (iOS TownMenuItemMove): destination list of the chimaera wing / the Rura items
struct TownMenuItemMove : menu::MenuBase {
    menu::MenuItem menuItem_;                   // 0x01C
    CursorMoveGridLoop navigator_;              // 0x080
    status::UseActionParam useActionParam_;     // 0x08C
    int isUse_;                                 // 0x6EC the action flow runs
    short townList_[38];                        // 0x6F0 the Rura destinations (MenuDataCommon::isRuraEnable)
    short itemID_;                              // 0x73C
    char townCount_;                            // 0x73E

    virtual void menuSetup();
    virtual void menuExecute();
    virtual void menuDraw();
    virtual void menuUpdate();
    void execRura();
};

extern TownMenuItemMove gTownMenuItemMove;
