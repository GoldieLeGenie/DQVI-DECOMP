#pragma once
#include <globaldefs.h>
#include "main/menu/MenuBase.hpp"
#include "main/menu/CursorMoveGridLoop.hpp"

namespace menu {
    // best dresser contest: choice of the member who enters (code in ov020, instance in ov013)
    struct MaterielMenuContestChara : MenuBase {
        MenuItem menuItem_;                     // 0x1C
        CursorMoveGridLoop navigator_;          // 0x80
        signed char mode_;                      // 0x8C message step
        signed char charaCount_;                // 0x8D

        virtual void menuSetup();
        virtual void menuExecute();
        virtual void menuDraw();
        virtual void menuUpdate();
        void selectYes();
        void selectNo();
        void showMessage(int message1, int message2, int message3);
    };

    extern MaterielMenuContestChara gMaterielMenuContestChara;
}
