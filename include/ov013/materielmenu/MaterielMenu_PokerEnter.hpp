#pragma once
#include <globaldefs.h>
#include "main/menu/MenuBase.hpp"

// DQ VI (ov013): yes/no question before entering the poker table
struct MaterielMenu_PokerEnter : menu::MenuBase {
    int answer_;                                // 0x1C 1: yes

    virtual void menuSetup();
    virtual void menuExecute();
    virtual void menuDraw();
    virtual void menuUpdate();
};

extern MaterielMenu_PokerEnter gMaterielMenu_PokerEnter;
