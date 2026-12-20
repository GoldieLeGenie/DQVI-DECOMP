#pragma once
#include <globaldefs.h>
#include "main/menu/MenuBase.hpp"

// DQ VI (main; DQ V had it in ov019): opens the materiel (shop, inn, church...) windows of overlay 13
struct MaterielMenu_WINDOW_MANAGER {
    int menuType_;                              // 0x00 -1: none
    int closeMaterielMenu_;                     // 0x04 set when the window is closed

    MaterielMenu_WINDOW_MANAGER();
    ~MaterielMenu_WINDOW_MANAGER();
    static MaterielMenu_WINDOW_MANAGER* getSingleton();
    void openMaterielWindow(int menuType);
    void closeMaterielWindow(menu::MenuBase* menu);
};
