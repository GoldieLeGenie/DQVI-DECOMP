#pragma once
#include <globaldefs.h>

namespace btl {
    struct SetFlagInfo {
        short flagNo;                           // 0x0
        char flagType;                          // 0x2
        char type;                              // 0x3 DQ VI: the setDataInit_ bit of the entry
    };

    struct BattleScriptManager {
        static const int SET_BATTLE_END_FLAG_COUNT = 2;

        int setDataInit_;                       // 0x00
        SetFlagInfo flagInfo_[SET_BATTLE_END_FLAG_COUNT]; // 0x04

        BattleScriptManager();
        void clear();
        void setScriptBattleResult(int flagType, int flagNo, int victory);
        void checkScriptBattleResult();
    };

    extern BattleScriptManager gBattleScriptManager;
}
