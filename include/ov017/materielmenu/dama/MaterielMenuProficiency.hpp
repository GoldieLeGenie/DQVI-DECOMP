#pragma once
#include <globaldefs.h>
#include "main/menu/MenuBase.hpp"

namespace menu {
    // job mastery report: job level of each member and battles left to the next one (code in ov017, instance in ov013)
    struct MaterielMenuProficiency : MenuBase {
        enum PROFICIENCY_MODE {
            MODE_ASK = 0,
            MODE_END = 1,
        };

        signed char mode_;                      // 0x1C PROFICIENCY_MODE

        virtual void menuSetup();
        virtual void menuExecute();
        virtual void menuDraw();
        virtual void menuUpdate();
    };

    extern MaterielMenuProficiency gMaterielMenuProficiency;
}
