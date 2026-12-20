#pragma once
#include <globaldefs.h>
#include "main/menu/MenuBase.hpp"
#include "main/menu/CursorMoveGridLoop.hpp"

namespace menu {
    // church: revival and antidote for gold (code in ov019, instance in ov013)
    struct MaterielMenuChurchMiracle : MenuBase {
        enum MIRACLE_ORDER {
            MIRACLE_ORDER_REVIVAL = 0,
            MIRACLE_ORDER_ANTIDOTE = 1,
        };
        enum MIRACLE_STATUS {
            MIRACLE_NONE = -1,
            MIRACLE_CHECK = 0,
            MIRACLE_CHECKOK = 1,
            MIRACLE_CHECKNG = 2,
            MIRACLE_NG = 3,
            MIRACLE_ISEND = 4,
            MIRACLE_SOUND = 5,
            MIRACLE_SOUNDEND = 6,
        };
        enum HEAL_RESULT {
            HEAL_ENABLE = 0,
            HEAL_DISABLE = 1,
            HEAL_NEEDLESS = 2,
        };

        MenuItem menuItem_;                     // 0x1C
        CursorMoveGridLoop navigator_;          // 0x80
        int miracle_;                           // 0x8C MIRACLE_ORDER
        int activeChara_;                       // 0x90
        signed char charaCount_;                // 0x94
        int miracleStatus_;                     // 0x98 MIRACLE_STATUS
        int m_bOpen;                            // 0x9C the list opens when the message is shown
        int miracleAmount_[3];                  // 0xA0
        int soundType_;                         // 0xAC

        virtual void menuSetup();
        virtual void menuExecute();
        virtual void menuDraw();
        virtual void menuUpdate();
        void execMiracle();
        void makePayment();
        bool messageUpdate();
        void calcCost();
        void selectUpdate();
        bool listUpdate();
        void selectRevival();
        void selectRevivaled();
        void selectAntidote();
        void selectGoldCheck();
        void selectCheckNG();
        void selectNG();
        HEAL_RESULT isMiracle(int index, int miracle);
        void payOutMiracle();
        void openRootMenu();
        int getMiracleMessageNo(int index);
        void miracleSelect();                   // DQ V MenuTemplate_materiel::MATERIEL_ICON32_5x2_CHURCH
    };

    extern MaterielMenuChurchMiracle gMaterielMenuChurchMiracle;
}
