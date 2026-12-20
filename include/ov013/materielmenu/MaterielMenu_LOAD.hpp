#pragma once
#include <globaldefs.h>
#include "main/menu/MenuBase.hpp"
#include "main/menu/CursorMoveGridLoop.hpp"
#include "main/menu/DiaryInfo.hpp"
#include "main/profile/SaveLoad.hpp"

// adventure log (save file) selection menu of the title screen (DQ VI: ov013 0x02189ca4)
struct MaterielMenu_LOAD : menu::MenuBase {
    enum LOAD_STATUS {
        LOAD_MODESELECT = 0,
        LOAD_IS_RESUME = 1,
        LOAD_RESUME = 2,
        LOAD_DATACHECK = 3,
        LOAD_DATASELECT = 4,
        LOAD_ISOVERLOAD = 5,
        LOAD_NAMEEDIT = 6,
        LOAD_WRITECHECK = 7,
        LOAD_DELETECHECK = 8,
        LOAD_DELETEWAIT = 9,
        LOAD_LOADCHECK = 10,
        LOAD_ERROR = 11,
        LOAD_END = 12,
    };

    static const int ROOT_RESUME_COUNT;
    static const int ROOT_COUNT;
    static int activeDiaryNo_;

    menu::MenuItem rootItem_;                   // 0x1C
    menu::MenuItem dataItem_;                   // 0x80
    menu::MenuItem resumeItem_;                 // 0xE4
    LOAD_STATUS status_;                        // 0x148
    int menuMode_;                              // 0x14C
    int messageCounter_;                        // 0x150
    int firstDiary_;                            // 0x154
    int freeDiary_;                             // 0x158
    int country_;                               // 0x15C
    DiaryInfo diary_[4];                     // 0x160  [3] = resume data
    profile::CatalogView* catalogview_;         // 0x1C0
    int killResult_;                            // 0x1C4
    int makeResult_;                            // 0x1C8
    int wait_;                                  // 0x1CC
    int resumeExist_;                           // 0x1D0
    int deleteWaitFlag_;                        // 0x1D4
    int deleteWaitCounter_;                     // 0x1D8
    int deleteResult_;                          // 0x1DC

    virtual void menuSetup();
    virtual void menuExecute();
    virtual void menuDraw();
    virtual void menuUpdate();
    bool messageUpdate();
    void rootUpdate();
    void resumeUpdate();
    void dataSelectUpdate();
    bool getSaveData();
    bool getTrialSaveData();                    // DQ VI: g_trialMode set
    bool deleteDiary();
    int makeDiary();
    void changeStatus(LOAD_STATUS status);
    void closeMessage();
};

extern MaterielMenu_LOAD gMaterielMenu_LOAD;
