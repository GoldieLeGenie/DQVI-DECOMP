#pragma once
#include <globaldefs.h>
#include "main/menu/MenuBase.hpp"
#include "main/menu/CursorMoveGridLoop.hpp"

// town misc menu: settings (music volume, sound effect volume, battle speed)
struct TownMenu_OPERATION_SETTING : menu::MenuBase {
    menu::MenuItem bgmItem_;                    // 0x1C
    menu::MenuItem seItem_;                     // 0x80
    menu::MenuItem battleItem_;                 // 0xE4
    CursorMoveGridLoop navigator_;              // 0x148
    unsigned char prevMode_;                    // 0x154
    unsigned char mode_;                        // 0x155 0: battle speed, 1: music volume, 2: sound effect volume

    virtual void menuSetup();
    virtual void menuExecute();
    virtual void menuDraw();
    virtual void menuUpdate();
    void loadOptionValues();
    bool updateSettingItem(menu::MenuItem* menuItem, int mode);
    void drawSettingCursors();
};

extern TownMenu_OPERATION_SETTING gTownMenu_OPERATION_SETTING;
