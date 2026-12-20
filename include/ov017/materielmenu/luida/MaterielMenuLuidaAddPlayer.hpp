#pragma once
#include <globaldefs.h>
#include "main/menu/MenuBase.hpp"
#include "main/menu/CursorMoveGridLoop.hpp"

namespace menu {
    // Luida's bar: choice of the waiting member who joins the party (code in ov017, instance in ov013)
    struct MaterielMenuLuidaAddPlayer : MenuBase {
        enum ADD_PLAYER_MODE {
            MODE_OPEN = 0,
            MODE_SELECT = 1,
            MODE_RETURN = 2,                        // the member was chosen
            MODE_BOOKING = 3,                       // back from the map change, nobody left to add
        };

        MenuItem menuItem_;                     // 0x1C
        CursorMoveGridLoop navigator_;          // 0x80
        signed char mode_;                      // 0x8C ADD_PLAYER_MODE

        virtual void menuSetup();
        virtual void menuExecute();
        virtual void menuDraw();
        virtual void menuUpdate();
        void messageUpdate();
        void returnRoot();
    };

    extern MaterielMenuLuidaAddPlayer gMaterielMenuLuidaAddPlayer;
}
