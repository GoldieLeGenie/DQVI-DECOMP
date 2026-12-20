#pragma once
#include <globaldefs.h>
#include "main/menu/MenuBase.hpp"

// DQ VI: town misc menu, quit (suspend save); a menu of its own in DQ VI (DQ V did it in TownMenu_OPERATION_ROOT)
struct TownMenu_OPERATION_ABORT : menu::MenuBase {
    int enableAbort_;                           // 0x1C the yes/no question was asked

    virtual void menuSetup();
    virtual void menuExecute();
    virtual void menuDraw();
    virtual void menuUpdate();
    void cancel();
};

extern TownMenu_OPERATION_ABORT gTownMenu_OPERATION_ABORT;
