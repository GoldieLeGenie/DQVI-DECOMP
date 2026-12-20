#pragma once
#include <globaldefs.h>
#include "main/menu/MenuBase.hpp"
#include "main/menu/CursorMoveGridLoop.hpp"

// shop: choose the item (and quantity) to buy (iOS menu::MaterielMenuShopBuyItem)
struct MaterielMenu_SHOP_BUYMENU : menu::MenuBase {
    enum BUYMENU_MODE {
        MODE_SELECT = 0,
        MODE_NEXT = 1,
        MODE_RETURN = 2,
    };

    menu::MenuItem menuItem_;                   // 0x1C
    CursorMoveGridLoop navigator_;              // 0x80
    int bought_;                                 // 0x8C set to 1 after a purchase (WHOSE::checkMoney)
    char mode_;                                 // 0x90

    virtual void menuSetup();
    virtual void menuExecute();
    virtual void menuDraw();
    virtual void menuUpdate();
    void checkBuy();
    void changeQuantity(bool add);
};

extern MaterielMenu_SHOP_BUYMENU gMaterielMenu_SHOP_BUYMENU;
