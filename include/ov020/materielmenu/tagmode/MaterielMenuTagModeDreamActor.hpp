#pragma once
#include <globaldefs.h>
#include "main/menu/MenuBase.hpp"
#include "main/menu/CursorMoveGridLoop.hpp"

namespace menu {
    // tag mode: first step of a new dream, choice of its actor (code in ov020, instance in ov013)
    struct MaterielMenuTagModeDreamActor : MenuBase {
        MenuItem menuItem_;                     // 0x1C
        CursorMoveGridLoop navigator_;          // 0x80
        signed char mode_;                      // 0x8C message step
        int open_;                              // 0x90 1: the list opens when the message waits

        virtual void menuSetup();
        virtual void menuExecute();
        virtual void menuDraw();
        virtual void menuUpdate();
        void selectYes();
        void selectNo();
        void actorSelect(MenuItem* menuitem, int active, int count);   // 6x2 grid of the actors
    };

    extern MaterielMenuTagModeDreamActor gMaterielMenuTagModeDreamActor;
}
