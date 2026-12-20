#pragma once
#include <globaldefs.h>
#include "main/menu/MenuBase.hpp"
#include "main/status/UseActionParam.hpp"

// town item menu: use of an item without target selection
// DQ VI: the item is used by action::NormalActionFlowManager (DQ V had its own message code)
struct TownMenuItemSelectCommandUse : menu::MenuBase {
    status::UseActionParam useActionParam_;     // 0x01C
    int isUse_;                                 // 0x67C the action flow runs
    short itemID_;                              // 0x680

    virtual void menuSetup();
    virtual void menuExecute();
    virtual void menuDraw();
    virtual void menuUpdate();
    void useItemNoTarget();
    void closeMenuCheck();
    void resultItem();
};

extern TownMenuItemSelectCommandUse gTownMenuItemSelectCommandUse;
