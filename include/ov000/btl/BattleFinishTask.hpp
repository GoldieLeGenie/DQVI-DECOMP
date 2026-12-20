#pragma once
#include <globaldefs.h>
#include "ov000/btl/BattleTaskMonsterDisappear.hpp"
#include "ov000/btl/BattleTaskMonsterEscape.hpp"
#include "ov000/btl/BattleTaskStealItem.hpp"
#include "ov000/btl/BattleTaskVictory.hpp"

namespace btl {
    // DQ VI (iOS name): the end of the battle (victory messages, experience, level ups, gold, items)
    struct BattleFinishTask : SequentialTaskManager {
        enum LastTask {
            LastNone = 0,
            LastDefeat = 1,                             // defeatMonster_ or monsterDisappear_
            LastExp = 2,
            LastLevelup = 3,
            LastJobLevelup = 4,
            LastJobLv1 = 5,
            LastGold = 6,
            LastStealItem = 7,
            LastItem = 8,
        };

        BattleTaskDefeatMonster defeatMonster_;         // 0x008C
        BattleTaskMonsterDisappear monsterDisappear_;   // 0x0130
        BattleTaskMonsterEscape monsterEscape_;         // 0x01D4
        BattleTaskExp exp_;                             // 0x0270
        BattleTaskLevelupAll levelup_;                  // 0x0314
        BattleTaskJobLevelupAll jobLevelup_;            // 0x0CCC
        BattleTaskJobLv1All jobLv1_;                    // 0x13E4
        BattleTaskGold gold_;                           // 0x1A5C
        BattleTaskStealItem stealItem_;                 // 0x1B50
        BattleTaskItem item_;                           // 0x1C10

        virtual void initialize_user();
        virtual void terminate_user();
    };
}
