#pragma once
#include <globaldefs.h>
#include "main/menu/MenuBase.hpp"
#include "main/status/UseActionParam.hpp"
#include "main/menu/CursorMoveGridLoop.hpp"

// town spell menu: destination of the return spell
struct TownMenu_MAGIC_MOVE : menu::MenuBase {
    menu::MenuItem menuItem_;                   // 0x1C
    CursorMoveGridLoop navigator_;           // 0x80
    status::UseActionParam useActionParam_;     // 0x08C DQ VI: the spell is cast by action::NormalActionFlowManager
    int isUse_;                                 // 0x6EC the action flow runs
    short townCount_;                           // 0x6F0
    short moveTown_[38];                        // 0x6F2 the Rura destinations (MenuDataCommon::isRuraEnable)

    virtual void menuSetup();
    virtual void menuExecute();
    virtual void menuDraw();
    virtual void menuUpdate();
    void moveTown();
};

extern TownMenu_MAGIC_MOVE gTownMenu_MAGIC_MOVE;
