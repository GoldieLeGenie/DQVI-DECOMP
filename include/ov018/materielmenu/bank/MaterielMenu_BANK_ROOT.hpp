#pragma once
#include <globaldefs.h>
#include "main/menu/MenuBase.hpp"
#include "main/menu/CursorMoveGridLoop.hpp"

// bank: deposit / withdraw / quit (code in ov018, instance in ov013)
struct MaterielMenu_BANK_ROOT : menu::MenuBase {
    enum ROOT_MODE {
        ROOT_START = 0,
        ROOT_MESSAGE = 1,
        ROOT_SELECT = 2,
        ROOT_END = 3,
    };

    menu::MenuItem menuItem_;                   // 0x1C
    CursorMoveGridLoop navigator_;              // 0x80
    int lastMessage_;                           // 0x8C index of the last greeting message (shown again after closing)
    char m_state;                               // 0x90

    virtual void menuSetup();
    virtual void menuExecute();
    virtual void menuDraw();
    virtual void menuUpdate();
    void closeBank();
};

extern MaterielMenu_BANK_ROOT gMaterielMenu_BANK_ROOT;
