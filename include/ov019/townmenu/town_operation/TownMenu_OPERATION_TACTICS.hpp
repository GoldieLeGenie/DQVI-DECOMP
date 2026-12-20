#pragma once
#include <globaldefs.h>
#include "main/menu/MenuBase.hpp"
#include "main/menu/CursorMoveGridLoop.hpp"

// town misc menu: tactics of the party members
struct TownMenu_OPERATION_TACTICS : menu::MenuBase {
    menu::MenuItem tacticsItem_;                // 0x1C
    menu::MenuItem charaItem_;                  // 0x80
    CursorMoveGridLoop navigator_;              // 0xE4
    char playerList_[10];                       // 0xF0 DQ VI: terminated by the party count
    unsigned char mode_;                        // 0xFA 0: character selection, 1: tactics selection
    unsigned char prevMode_;                    // 0xFB
    unsigned char charaCount_;                  // 0xFC

    virtual void menuSetup();
    virtual void menuExecute();
    virtual void menuDraw();
    virtual void menuUpdate();
    void loadActiveTactics();
    void applyTactics();
};

extern TownMenu_OPERATION_TACTICS gTownMenu_OPERATION_TACTICS;
