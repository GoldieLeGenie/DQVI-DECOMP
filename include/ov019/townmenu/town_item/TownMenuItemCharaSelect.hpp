#pragma once
#include <globaldefs.h>
#include "main/menu/MenuBase.hpp"
#include "main/menu/CursorMoveGridLoop.hpp"

// town item menu: selection of the character (or the bag) whose items are listed
struct TownMenuItemCharaSelect : menu::MenuBase {
    menu::MenuItem menuItem_;                   // 0x1C
    CursorMoveGridLoop navigator_;              // 0x80
    int isCloseMenu_;                           // 0x8C close the town menu after the message
    unsigned char charaCount_;                  // 0x90

    virtual void menuSetup();
    virtual void menuExecute();
    virtual void menuDraw();
    virtual void menuUpdate();
    void selectFirstUnequippedItem();
};

extern TownMenuItemCharaSelect gTownMenuItemCharaSelect;
