#pragma once
#include <globaldefs.h>
#include "main/menu/MenuBase.hpp"
#include "main/menu/CursorMoveGridLoop.hpp"

// DQ VI (ov013): slime arena reception, pick the monster that will fight
struct MaterielMenu_ARENA_ENTRY : menu::MenuBase {
    enum STATUS {
        STATUS_ASK = 0,
        STATUS_SELECT = 2,
        STATUS_NOT_MONSTER = 3,
        STATUS_DEAD = 4,
        STATUS_NO_MONSTER = 5,
        STATUS_APATHY = 6,
        STATUS_ASK_CHAMPION = 8,
        STATUS_ALL_WON = 9,
        STATUS_END = 10,
    };

    menu::MenuItem menuItem_;                   // 0x1C
    CursorMoveGridLoop cursor_;                 // 0x80
    int status_;                                // 0x8C
    int answer_;                                // 0x90 yes to the last question
    int message_;                               // 0x94 the message of status_ is to be shown
    int count_;                                 // 0x98
    int player_;                                // 0x9C

    virtual void menuSetup();
    virtual void menuExecute();
    virtual void menuDraw();
    virtual void menuUpdate();
    bool messageUpdate();
    void statusUpdate();
    void selectUpdate();
    void setStatus(int status);
    bool isArenaMember(int playerIndex);        // a monster
    bool hasNoArenaMember();                    // no monster alive in the party
    void startArena();
    void closeWindow();
};

extern MaterielMenu_ARENA_ENTRY gMaterielMenu_ARENA_ENTRY;

void drawArenaParty();                          // ov013
