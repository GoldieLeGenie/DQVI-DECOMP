#pragma once
#include <globaldefs.h>
#include "main/task/BaseTask.hpp"
#include "ov000/btl/BattleRoundEnd.hpp"
#include "ov000/btl/BattleRoundExecute.hpp"
#include "ov000/btl/BattleRoundSetup.hpp"
#include "ov000/btl/BattleRoundStart.hpp"

namespace btl {
    // DQ VI (iOS name): one round of the battle
    struct BattleRound : SequentialTaskManager {
        BattleRoundStart start_;                        // 0x08C
        BattleRoundSetup setup_;                        // 0x128
        BattleRoundExecute execute_;                    // 0x1BC
        BattleRoundExecute recovery_;                   // 0x254
        BattleRoundExecute venom_;                      // 0x2EC
        BattleRoundEnd end_;                            // 0x384

        virtual void initialize_user();
        virtual void terminate_user();
        int isTurnEnd();
    };
}
