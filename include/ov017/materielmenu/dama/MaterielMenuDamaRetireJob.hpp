#pragma once
#include <globaldefs.h>
#include "main/menu/MenuBase.hpp"

namespace menu {
    // Dharma temple: the chosen member leaves his job (code in ov017, instance in ov013)
    struct MaterielMenuDamaRetireJob : MenuBase {
        enum RETIRE_MODE {
            MODE_CHECK = 0,
            MODE_NO_JOB = 1,
            MODE_SOUND = 2,
            MODE_RETIRED = 3,
            MODE_END = 4,
        };

        signed char mode_;                      // 0x1C RETIRE_MODE

        virtual void menuSetup();
        virtual void menuExecute();
        virtual void menuDraw();
        virtual void menuUpdate();
        void selectYes();
        void selectNo();
    };

    extern MaterielMenuDamaRetireJob gMaterielMenuDamaRetireJob;
}
