#pragma once
#include <globaldefs.h>
#include "main/menu/MenuBase.hpp"

// party chat window (talk to the party members)
struct TownMenu_PARTY_TALK : menu::MenuBase {
    int count_[3];                              // 0x1C message counts; a yes/no talk: end of the question, of the yes answer, of the no answer
    char mode_;                                 // 0x28 1: yes/no question, 2: last messages

    virtual void menuSetup();
    virtual void menuExecute();
    virtual void menuDraw();
    virtual void menuUpdate();
};

extern TownMenu_PARTY_TALK gTownMenu_PARTY_TALK;
