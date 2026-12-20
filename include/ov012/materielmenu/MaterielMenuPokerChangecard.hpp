#pragma once
#include <globaldefs.h>
#include "main/menu/MenuBase.hpp"
#include "main/menu/CursorMoveGridLoop.hpp"

namespace menu {
    // poker: card change menu (DQ VI: code in ov008, instance in ov013; the card animations are in casino::PokerAction)
    struct MaterielMenuPokerChangecard : MenuBase {
        MenuItem menuItem_;                     // 0x1C cards
        MenuItem dealItem_;                     // 0x80 deal button
        CursorMoveGridLoop navigator_;          // 0xE4
        CursorMoveGridLoop dealNavigator_;      // 0xF0
        int isWin_;                             // 0xFC won: draw the won coins
        int isPlaySound_;                       // 0x100
        int betCoin_;                           // 0x104
        int getCoin_;                           // 0x108
        int haveCoin_;                          // 0x10C
        signed char gameMode_;                  // 0x110
        signed char cardPosition_;              // 0x111
        signed char effectCount_;               // 0x112
        signed char animation_;                 // 0x113

        virtual void menuSetup();
        virtual void menuExecute();
        virtual void menuDraw();
        virtual void menuUpdate();
        bool messageUpdata();
        void menuUpdata();
        void changeCard();
        void updateAnimation();
        void setSoundNo();
        void updateWinningCardEffect();
        void countUpWinCoin();
        void selectYes();
        void selectNo();
        void showMessage(int message, int message2);
    };

    extern MaterielMenuPokerChangecard gMaterielMenuPokerChangecard;
}
