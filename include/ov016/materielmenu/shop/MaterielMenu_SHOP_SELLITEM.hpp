#pragma once
#include <globaldefs.h>
#include "main/menu/MenuBase.hpp"
#include "main/menu/CursorMoveGridLoop.hpp"

// shop: choose the item of a party member to sell (DQ V UnkMaterielMenu_0218a624)
struct MaterielMenu_SHOP_SELLITEM : menu::MenuBase {
    menu::MenuItem menuItem_;                   // 0x1C
    CursorMoveGridLoop navigator_;              // 0x80

    virtual void menuSetup();
    virtual void menuExecute();
    virtual void menuDraw();
    virtual void menuUpdate();
    void drawSellItemScreen();
};

extern MaterielMenu_SHOP_SELLITEM gMaterielMenu_SHOP_SELLITEM;
