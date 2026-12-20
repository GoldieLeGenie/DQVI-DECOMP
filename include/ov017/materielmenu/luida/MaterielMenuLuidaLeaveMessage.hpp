#pragma once
#include <globaldefs.h>
#include "main/menu/MenuBase.hpp"

namespace menu {
    // Luida's bar: the chosen member leaves the party (code in ov017, instance in ov013)
    struct MaterielMenuLuidaLeaveMessage : MenuBase {
        enum LEAVE_MODE {
            MODE_LEAVE_CHECK = 0,                   // asks whether the member really leaves
            MODE_DEATH_CHECK = 1,                   // same for a dead member
            MODE_LEAVE = 2,
            MODE_RETURN = 3,                        // offers to choose another member
            MODE_END = 4,
        };

        int unused_1c;                             // 0x1C
        signed char mode_;                      // 0x20 LEAVE_MODE
        signed char activeChara_;               // 0x21
        signed char activeCharaIndex_;          // 0x22

        static int target_;                     // player index of the member who left

        virtual void menuSetup();
        virtual void menuExecute();
        virtual void menuDraw();
        virtual void menuUpdate();
        void selectYes();
        void selectNo();
        void leavePlayer();
        void returnMenuMessage();
        void returnRoot();
        bool isAllDeath();
    };

    extern MaterielMenuLuidaLeaveMessage gMaterielMenuLuidaLeaveMessage;
}
