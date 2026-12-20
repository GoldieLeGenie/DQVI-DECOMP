#pragma once
#include "main/menu/MenuBase.hpp"

namespace menu {
    struct TownShopMenu : MenuBase {
        int type_;                                  // 0x1C

        TownShopMenu();
        ~TownShopMenu();
        virtual void menuSetup();
        virtual void menuExecute();
        virtual void menuDraw();
        virtual void menuUpdate();
        int setPage(int page);                      // 1 when the page has shops
        bool nextPage();
    };
}

extern menu::TownShopMenu gTownShopMenu;          // DQ VI overlay 11
