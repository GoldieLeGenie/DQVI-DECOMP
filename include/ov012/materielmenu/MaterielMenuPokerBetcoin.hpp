#pragma once
#include <globaldefs.h>
#include "main/menu/MenuBase.hpp"
#include "main/menu/CursorMoveGridLoop.hpp"

namespace menu {
    // poker: coin bet menu (DQ VI: code in ov008, instance in ov013)
    struct MaterielMenuPokerBetcoin : MenuBase {
        MenuItem menuItem_;                     // 0x1C
        CursorMoveGridLoop navigator_;          // 0x80
        int blink_;                             // 0x8C
        signed char messageMode_;               // 0x90
        signed char blinkCount_;                // 0x91

        virtual void menuSetup();
        virtual void menuExecute();
        virtual void menuDraw();
        virtual void menuUpdate();
        int updateBetInput();
        void updateMessage();
        void updateBlink();
    };

    extern MaterielMenuPokerBetcoin gMaterielMenuPokerBetcoin;
}
