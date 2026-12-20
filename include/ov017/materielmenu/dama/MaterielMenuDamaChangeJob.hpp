#pragma once
#include <globaldefs.h>
#include "main/menu/MenuBase.hpp"
#include "main/menu/CursorMoveGridLoop.hpp"

namespace menu {
    // Dharma temple: choice of the new job of the member (code in ov017, instance in ov013)
    struct MaterielMenuDamaChangeJob : MenuBase {
        enum CHANGEJOB_MODE {
            MODE_SELECT = 0,
            MODE_RETURN = 1,
            MODE_CHECK = 2,
            MODE_MASTERED_CHECK = 3,                // the job is already mastered
            MODE_SOUND = 4,
            MODE_END = 5,
        };

        MenuItem menuItem_;                     // 0x1C
        CursorMoveGridLoop navigator_;          // 0x80
        int jobList_[18];                       // 0x8C jobs the member can take
        signed char mode_;                      // 0xD4 CHANGEJOB_MODE
        signed char jobCount_;                  // 0xD5

        virtual void menuSetup();
        virtual void menuExecute();
        virtual void menuDraw();
        virtual void menuUpdate();
        void selectYes();
        void selectNo();
        void changeJob();
    };

    extern MaterielMenuDamaChangeJob gMaterielMenuDamaChangeJob;
}
