#pragma once
#include <globaldefs.h>
#include "main/menu/MenuBase.hpp"
#include "main/menu/CursorMoveGridLoop.hpp"

// town item menu: item list of the selected character (or of the bag)
// DQ VI: the museum souvenirs of DQ V (meisanhin) are gone
struct TownMenuItemSelectChara : menu::MenuBase {
    menu::MenuItem menuItem_;                   // 0x1C
    CursorMoveGridLoop navigator_;              // 0x80
    int activeFukuro_;                          // 0x8C

    virtual void menuSetup();
    virtual void menuExecute();
    virtual void menuDraw();
    virtual void menuUpdate();
};

extern TownMenuItemSelectChara gTownMenuItemSelectChara;
