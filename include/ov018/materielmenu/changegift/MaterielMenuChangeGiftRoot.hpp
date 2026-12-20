#pragma once
#include <globaldefs.h>
#include "main/menu/MenuBase.hpp"

namespace menu {
    // casino prize exchange counter (code in ov018, instance in ov013)
    struct MaterielMenuChangeGiftRoot : MenuBase {
        enum CHANGEGIFT {
            CHANGEGIFT_FIRST = 0,
            CHANGEGIFT_CHECK = 1,
            CHANGEGIFT_CHANGE = 2,
            CHANGEGIFT_BACK = 3,
            CHANGEGIFT_SELECT = 4,
            CHANGEGIFT_END = 5,
        };

        signed char mode_;                      // 0x1C

        virtual void menuSetup();
        virtual void menuExecute();
        virtual void menuDraw();
        virtual void menuUpdate();
        void selectYes();
        void openMessage(int index1, int index2, int index3);
    };

    extern MaterielMenuChangeGiftRoot gMaterielMenuChangeGiftRoot;
}
