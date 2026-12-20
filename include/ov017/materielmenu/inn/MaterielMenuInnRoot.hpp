#pragma once
#include <globaldefs.h>
#include "main/menu/MenuBase.hpp"

namespace menu {
    // inn: price for the party, stay with fade out/in, revives the dead members (code in ov017, instance in ov013)
    struct MaterielMenuInnRoot : MenuBase {
        enum INN_TYPE {
            TYPE_NORMAL = 0,
            TYPE_ARAKURE = 1,
            TYPE_SUGOROKU = 2,
        };
        enum INN_MODE {
            INN_BRACKOUT = 0,
            INN_CHECKMONEY = 1,
            INN_END_MAPCHANGE = 2,
            INN_END = 3,
        };
        enum FADE_MODE {
            FADE_OUT = 0,
            FADE_SOUND = 1,
            FADE_END = 2,
        };

        int extraInnType_;                      // 0x1C INN_TYPE
        short innCharge_;                       // 0x20
        signed char mode_;                      // 0x22 INN_MODE
        signed char fadeMode_;                  // 0x23 FADE_MODE

        virtual void menuSetup();
        virtual void menuExecute();
        virtual void menuDraw();
        virtual void menuUpdate();
        void selectYes();
        void checkMoney();
        void fadeEffect();
        void showMessage(int mesIndex0, int mesIndex1);
        void revivalParty();
    };

    extern MaterielMenuInnRoot gMaterielMenuInnRoot;
}
