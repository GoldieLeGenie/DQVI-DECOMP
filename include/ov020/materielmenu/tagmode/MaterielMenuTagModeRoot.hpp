#pragma once
#include <globaldefs.h>
#include "main/menu/MenuBase.hpp"
#include "main/menu/CursorMoveGridLoop.hpp"

namespace menu {
    // tag mode: commands (exchange, make a dream, delete a dream, visit a dream place, quit) (code in ov020, instance in ov013)
    struct MaterielMenuTagModeRoot : MenuBase {
        MenuItem menuItem_;                     // 0x1C
        CursorMoveGridLoop navigator_;          // 0x80
        signed char command_;                   // 0x8C command and message step
        int open_;                              // 0x90 1: the commands open when the message waits
        int back_;                              // 0x94 1: back from a sub menu

        virtual void menuSetup();
        virtual void menuExecute();
        virtual void menuDraw();
        virtual void menuUpdate();
        void selectYes();
        void selectNo();
        void selectCommand();
        void rootSelect();                      // command list
    };

    extern MaterielMenuTagModeRoot gMaterielMenuTagModeRoot;
}
