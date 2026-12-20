#pragma once
#include <globaldefs.h>
#include "main/menu/MenuBase.hpp"
#include "main/menu/CursorMoveGridLoop.hpp"

namespace menu {
    // Luida's bar: choice of the member who leaves the party (code in ov017, instance in ov013)
    struct MaterielMenuLuidaLeavePlayer : MenuBase {
        enum LEAVE_PLAYER_MODE {
            MODE_SELECT = 0,
            MODE_END = 1,
        };

        MenuItem menuItem_;                     // 0x1C
        CursorMoveGridLoop navigator_;          // 0x80
        int fromRoot_;                          // 0x8C 1: opened from the bar menu (cancel asks before returning)
        signed char mode_;                      // 0x90 LEAVE_PLAYER_MODE

        virtual void menuSetup();
        virtual void menuExecute();
        virtual void menuDraw();
        virtual void menuUpdate();
    };

    extern MaterielMenuLuidaLeavePlayer gMaterielMenuLuidaLeavePlayer;
}
