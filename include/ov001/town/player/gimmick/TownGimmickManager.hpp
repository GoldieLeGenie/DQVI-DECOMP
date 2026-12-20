#pragma once
#include <globaldefs.h>
#include "ov001/town/player/gimmick/TownGimmickBase.hpp"

namespace twn {
    // DQ VI (iOS twn::TownGimmickManager): the town gimmicks (trap, ice sign, saint statues)
    struct TownGimmickManager {
        enum TOWN_GIMMICK {
            GIMMICK_TRAP = 0,
            GIMMICK_ICE = 1,
            GIMMICK_SAINT = 2,
            GIMMICK_MAX = 3,
        };

        TownGimmickBase* gimmick_[GIMMICK_MAX];     // 0x000
        int current_;                               // 0x00C
        TownGimmickTrap trap_;                      // 0x010
        TownGimmickIceKanb ice_;                    // 0x0CC
        TownGimmickSaint saint_;                    // 0x190

        static TownGimmickManager& getSingleton();
        void initialize();
        void setTrap();
        void saveBattleBefore();
        void setIce();
        void setSaint();
        void execute();
        int isEnd();
        int getNextAction();
        void registGimmick(TOWN_GIMMICK type, TownGimmickBase& gimmick);
    };
}
