#pragma once
#include <globaldefs.h>
#include "main/menu/MenuBase.hpp"
#include "main/menu/CursorMoveGridLoop.hpp"

// town misc menu: party order
struct TownMenu_OPERATION_SHIFT_PARTY : menu::MenuBase {
    int carriageEnable_;                        // 0x1C
    int enableEnter_;                           // 0x20
    char selectChara_[8];                       // 0x24 members that can be ordered
    char selectCharaAllocation_[4];             // 0x2C
    char restList_[8];                          // 0x30 DQ VI: members not placed yet
    char npcPosition_;                          // 0x38
    unsigned char selectCharaMaxCount_;         // 0x39
    unsigned char shiftPartyCharaCount_;        // 0x3A
    unsigned char restCount_;                   // 0x3B
    menu::MenuItem menuItem_;                   // 0x3C
    CursorMoveGridLoop navigator_;              // 0xA0

    virtual void menuSetup();
    virtual void menuExecute();
    virtual void menuDraw();
    virtual void menuUpdate();
    void initializeList();
    void selectMember();
    void chengeChara();
    void setRestList();
};

extern TownMenu_OPERATION_SHIFT_PARTY gTownMenu_OPERATION_SHIFT_PARTY;
