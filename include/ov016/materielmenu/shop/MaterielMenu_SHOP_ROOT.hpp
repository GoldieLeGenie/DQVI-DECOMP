#pragma once
#include <globaldefs.h>
#include "main/menu/CursorMoveGridLoop.hpp"
#include "main/menu/MenuBase.hpp"

// shop: buy / sell / quit (iOS menu::MaterielMenuShopRoot; code in ov016, instance in ov013)
struct MaterielMenu_SHOP_ROOT : menu::MenuBase {
    enum SHOP_MODE {
        SHOP_START = 0,
        SHOP_MESWAIT = 1,
        SHOP_SELECT = 2,
        SHOP_NEXT = 3,
        SHOP_END = 4,
    };
    enum PLAYER_ACTION {
        BUY_ITEM = 0,
        SELL_ITEM = 1,
        CANCEL_ITEM = 2,
    };

    menu::MenuItem menuItem_;                   // 0x1C
    CursorMoveGridLoop navigator_;              // 0x80
    char mode_;                                 // 0x8C

    virtual void menuSetup();
    virtual void menuExecute();
    virtual void menuDraw();
    virtual void menuUpdate();
    void execConduct();
    void showMessage(int mes);
    void drawShopScreen();
};

extern MaterielMenu_SHOP_ROOT gMaterielMenu_SHOP_ROOT;
