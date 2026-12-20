#pragma once
#include <globaldefs.h>
#include "main/task/BaseTask.hpp"

namespace btl {
    // DQ VI (iOS name): a monster falls asleep when the battle starts (job ability, PartyStatusJobUtility::isJobSleep)
    struct BattleTaskSleep00 : BaseTask {
        int nextMessage_;                               // 0x08 another message follows: the cursor stays
        int monster_;                                   // 0x0C monster party index

        virtual void initialize();                      // iOS setup
        virtual int isEnd();
    };

    // DQ VI (iOS name)
    struct BattleTaskSleep : SequentialTaskManager, BaseTask {
        int nextMessage_;                               // 0x94
        BattleTaskSleep00 sleep00_;                     // 0x98

        virtual void initialize_user();
        virtual void terminate_user();
        virtual int isEnd();
    };
}
