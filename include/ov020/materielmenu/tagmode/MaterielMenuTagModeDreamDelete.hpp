#pragma once
#include <globaldefs.h>
#include "main/menu/MenuBase.hpp"
#include "main/menu/CursorMoveGridLoop.hpp"

namespace menu {
    // tag mode: list of the received dreams, deletes the chosen one (code in ov020, instance in ov013)
    struct MaterielMenuTagModeDreamDelete : MenuBase {
        MenuItem menuItem_;                     // 0x1C
        CursorMoveGridLoop navigator_;          // 0x80
        int mode_;                              // 0x8C message step
        signed char dreamCount_;                // 0x90
        int open_;                              // 0x94 1: the list opens when the message waits

        virtual void menuSetup();
        virtual void menuExecute();
        virtual void menuDraw();
        virtual void menuUpdate();
        void selectYes();
        void selectNo();
    };

    extern MaterielMenuTagModeDreamDelete gMaterielMenuTagModeDreamDelete;
}
