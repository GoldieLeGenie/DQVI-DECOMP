#pragma once
#include <globaldefs.h>
#include "main/menu/MenuBase.hpp"

namespace menu {
    // tag mode: input of the text of a new dream (code in ov020, instance in ov013)
    struct MaterielMenuTagModeDreamMessage : MenuBase {
        int mode_;                              // 0x1C message step
        int shown_;                             // 0x20 a message hides the screen

        virtual void menuSetup();
        virtual void menuExecute();
        virtual void menuDraw();
        virtual void menuUpdate();
        void selectYes();
        void selectNo();
        bool isTagMode();
    };

    extern MaterielMenuTagModeDreamMessage gMaterielMenuTagModeDreamMessage;
}
