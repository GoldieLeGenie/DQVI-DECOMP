#pragma once
#include <globaldefs.h>
#include "main/menu/MenuBase.hpp"
#include "main/menu/CursorMoveGridLoop.hpp"

namespace menu {
    // casino coin counter: amount selection, one cursor per digit (code in ov018, instance in ov013)
    struct MaterielMenuSaleCoinRoot : MenuBase {
        enum BUY_COIN_MODE {
            MODE_FIRST = 0,
            MODE_BACK = 1,
            MODE_SELECT = 2,
            MODE_END = 3,
        };

        MenuItem menuItem_;                     // 0x1C
        CursorMoveGridLoop navigator_;          // 0x80
        int blink_;                             // 0x8C blinks the cursor
        int coinMax_;                           // 0x90 coins the party's gold can buy
        int coin_;                              // 0x94
        unsigned char blinkCount_;              // 0x98 blink frame counter
        unsigned char mode_;                    // 0x99 BUY_COIN_MODE

        virtual void menuSetup();
        virtual void menuExecute();
        virtual void menuDraw();
        virtual void menuUpdate();
        void setMode(char mode) { mode_ = mode; }
        bool messageUpdata();
        void buyCoinUpdata();
        void showMessage(int index1, int index2, int index3);
        void coinSelect();                      // DQ V MenuTemplate_materiel::MATERIEL_COIN_SELECT
    };

    extern MaterielMenuSaleCoinRoot gMaterielMenuSaleCoinRoot;
}
