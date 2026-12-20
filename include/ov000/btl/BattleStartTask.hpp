#pragma once
#include <globaldefs.h>
#include "ov000/btl/BattleTaskEncount.hpp"
#include "ov000/btl/BattleTaskSleep.hpp"

namespace btl {
    // DQ VI (iOS name): the start of the battle
    struct BattleStartTask : SequentialTaskManager {
        BattleTaskEncount encount_;                     // 0x08C
        BattleTaskFirstAttack firstAttack_;             // 0x128
        BattleTaskStatus status_;                       // 0x1C8
        BattleTaskSleep sleep_;                         // 0x278

        virtual void initialize_user();
        virtual void terminate_user();
    };
}
