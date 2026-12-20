#pragma once
#include <globaldefs.h>
#include "main/menu/MenuBase.hpp"

// DQ VI (ov013): slime arena, choose the rank, pay the entry fee and set the slime that fights
// (opened by MaterielMenu_ARENA_ENTRY)
struct MaterielMenu_ARENA : menu::MenuBase {
    enum STATUS {
        STATUS_ASK = 0,
        STATUS_EXPLAIN = 1,
        STATUS_EXPLAIN_WAIT = 2,
        STATUS_RULES = 3,
        STATUS_SELECT = 4,
        STATUS_ASK_AGAIN = 5,
        STATUS_WON = 6,
        STATUS_ASK_PAY = 7,
        STATUS_NO_GOLD = 8,
        STATUS_ASK_CHAMPION = 9,
        STATUS_CHAMPION = 10,
        STATUS_BYE = 11,
        STATUS_CANCEL = 12,
        STATUS_ENTER = 13,
        STATUS_END = 14,
    };

    menu::MenuItem menuItem_;                   // 0x1C
    int status_;                                // 0x80
    int answer_;                                // 0x84 yes to the last question
    int message_;                               // 0x88 the message of status_ is to be shown
    int rank_;                                  // 0x8C
    int paramIndex_;                            // 0x90 ArenaParam record (rank_ + 1)

    virtual void menuSetup();
    virtual void menuExecute();
    virtual void menuDraw();
    virtual void menuUpdate();
    bool messageUpdate();
    void statusUpdate();
    void selectUpdate();
    int getRankStatus(int rank);
    bool payEntry(int rank);
    void setStatus(int status);
    void closeWindow();
    void showMessage(int message, int message2, int yesNo, int waitKey, int cursor);
    void setupParty();
};

extern MaterielMenu_ARENA gMaterielMenu_ARENA;
