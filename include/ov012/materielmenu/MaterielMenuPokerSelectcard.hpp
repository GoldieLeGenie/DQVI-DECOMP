#pragma once
#include <globaldefs.h>
#include "main/menu/MenuBase.hpp"
#include "main/menu/CursorMoveGridLoop.hpp"

namespace menu {
    // poker: double up where a card is picked against the dealer's card (DQ VI, iOS names; instance in ov013)
    struct MaterielMenuPokerSelectcard : MenuBase {
        MenuItem menuItem_;                     // 0x1C
        CursorMoveGridLoop navigator_;          // 0x80
        int isPlaySound_;                       // 0x8C
        int cardFlags_[5];                          // 0x90
        int win_;                               // 0xA4
        int unused_a8;                             // 0xA8
        int haveCoin_;                          // 0xAC
        int getCoin_;                           // 0xB0
        short doubleupCount_;                   // 0xB4
        signed char select_;                    // 0xB6 selected card (1-4)
        signed char waitCount_;                 // 0xB7
        int gameMode_;                          // 0xB8
        int animation_;                         // 0xBC

        virtual void menuSetup();
        virtual void menuExecute();
        virtual void menuDraw();
        virtual void menuUpdate();
        bool messageUpdate();
        void statusUpdate();
        void doubleupUpdate();
        int startDoubleup();
        void showMessage(int message, int message2);
        void pokerOpenCard(bool flag);
        void pokerReverseCard();
        void setSoundNo();
        void decideCard();
    };

    extern MaterielMenuPokerSelectcard gMaterielMenuPokerSelectcard;
}
