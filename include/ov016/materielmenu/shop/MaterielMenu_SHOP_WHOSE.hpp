#pragma once
#include <globaldefs.h>
#include "main/menu/MenuBase.hpp"
#include "main/menu/CursorMoveGridLoop.hpp"

// shop: choose who gets the bought item (iOS menu::MaterielMenuShopBuyChara)
struct MaterielMenu_SHOP_WHOSE : menu::MenuBase {
    menu::MenuItem menuItem_;                   // 0x1C
    CursorMoveGridLoop navigator_;              // 0x80
    int endMessage_;                            // 0x8C message shown when returning to the shop menu
    char activeItem_;                           // 0x90
    char mode_;                                 // 0x91

    virtual void menuSetup();
    virtual void menuExecute();
    virtual void menuDraw();
    virtual void menuUpdate();
    void haveMaxCheck();
    void selectYes();
    void selectNo();
    void yesSort();
    void checkMoney();
    void giveBuyItem();
    void showMessage(int mes1, int mes2);
};

extern MaterielMenu_SHOP_WHOSE gMaterielMenu_SHOP_WHOSE;
