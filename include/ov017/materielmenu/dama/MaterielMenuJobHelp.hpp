#pragma once
#include <globaldefs.h>
#include "main/menu/MenuBase.hpp"
#include "main/menu/CursorMoveGridLoop.hpp"

namespace menu {
    // job explanations: list of the jobs and their comments (code in ov017, instance in ov013)
    struct MaterielMenuJobHelp : MenuBase {
        enum JOBHELP_MODE {
            MODE_ASK = 0,
            MODE_LIST = 1,
            MODE_END = 3,
        };

        MenuItem menuItem_;                     // 0x1C
        CursorMoveGridLoop navigator_;          // 0x80
        int hasDragon_;                         // 0x8C the dragon job is known
        int hasHagure_;                         // 0x90 the liquid metal slime job is known
        signed char mode_;                      // 0x94 JOBHELP_MODE

        virtual void menuSetup();
        virtual void menuExecute();
        virtual void menuDraw();
        virtual void menuUpdate();
        void openMessage(int index1, int index2, int index3, int index4);
        void jobSelect(MenuItem* menuitem, int active, int count);
    };

    extern MaterielMenuJobHelp gMaterielMenuJobHelp;
}
