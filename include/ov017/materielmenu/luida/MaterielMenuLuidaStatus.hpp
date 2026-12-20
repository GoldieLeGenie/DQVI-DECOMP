#pragma once
#include <globaldefs.h>
#include "main/menu/MenuBase.hpp"
#include "main/menu/CursorMoveGridLoop.hpp"

namespace menu {
    // Luida's bar: status of the party members, four pages cycled with A/B (code in ov017, instance in ov013)
    struct MaterielMenuLuidaStatus : MenuBase {
        enum STATUS_PAGE {
            PAGE_STATUS = 0,                        // details, abilities, equipment
            PAGE_JOB = 1,
            PAGE_SPELL = 2,
            PAGE_SKILL = 3,
        };

        MenuItem menuItem_;                     // 0x1C
        CursorMoveGridLoop navigator_;          // 0x80
        signed char mode_;                      // 0x8C STATUS_PAGE

        virtual void menuSetup();
        virtual void menuExecute();
        virtual void menuDraw();
        virtual void menuUpdate();
        void setEnableSE();
        void returnRoot();
    };

    extern MaterielMenuLuidaStatus gMaterielMenuLuidaStatus;
}
