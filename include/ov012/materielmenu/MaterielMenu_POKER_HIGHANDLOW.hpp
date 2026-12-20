#pragma once
#include <globaldefs.h>
#include "main/menu/MenuBase.hpp"
#include "main/menu/CursorMoveGridLoop.hpp"

namespace menu {
    // poker: high and low double up (DQ VI: code in ov008, instance in ov013; card animations in casino::PokerAction)
    struct MaterielMenu_POKER_HIGHANDLOW : MenuBase {
        MenuItem menuItem_;                     // 0x1C
        CursorMoveGridLoop navigator_;          // 0x80
        int win_;                               // 0x8C
        int isPlaySound_;                       // 0x90
        int haveCoin_;                          // 0x94
        int getCoin_;                           // 0x98
        short doubleupCount_;                   // 0x9C
        signed char gameMode_;                  // 0x9E
        signed char animation_;                 // 0x9F

        virtual void menuSetup();
        virtual void menuExecute();
        virtual void menuDraw();
        virtual void menuUpdate();
        bool messageUpdate();
        void statusUpdate();
        void selectYes();
        void selectNo();
        void judgementHiAndLow();
        void showMessage(int message, int message2);
        void getCoinAction();
        void actionFade();
        void actionSwing();
        void actionMove();
        void setSoundNo();
    };

    extern MaterielMenu_POKER_HIGHANDLOW gMaterielMenuPokerHighAndLow;
}
