#pragma once
#include <globaldefs.h>
#include "main/menu/MenuBase.hpp"
#include "main/menu/CursorMoveGridLoop.hpp"

// shop: choose how many of a sack item to sell (DQ V UnkMaterielMenu_0218a5d0)
struct MaterielMenu_SHOP_SELLQUANTITY : menu::MenuBase {
    menu::MenuItem menuItem_;                   // 0x1C
    CursorMoveGridLoop navigator_;              // 0x80
    int isMessageShown_;                        // 0x8C
    char quantity_;                             // 0x90

    virtual void menuSetup();
    virtual void menuExecute();
    virtual void menuDraw();
    virtual void menuUpdate();
    void changeQuantity(bool add);
    void setupMenuItem();
    void drawSellQuantityScreen();
};

extern MaterielMenu_SHOP_SELLQUANTITY gMaterielMenu_SHOP_SELLQUANTITY;
