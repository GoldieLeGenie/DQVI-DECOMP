#pragma once
#include <globaldefs.h>
#include "main/task/BaseTask.hpp"

namespace btl {
    // DQ VI (iOS name): "X stole an item" message (thief job)
    struct BattleExecStealItem : BaseTask {
        int nextMessage_;                               // 0x08 another victory message follows: the cursor stays
        int itemIndex_;                                 // 0x0C
        int playerIndex_;                               // 0x10

        virtual void initialize();                      // iOS setup
        virtual int isEnd();
    };

    // DQ VI (iOS name): gives the stolen item (0xed: a mini medal)
    struct BattleExecStealItem01 : BaseTask {
        int nextMessage_;                               // 0x08
        int itemIndex_;                                 // 0x0C
        int playerIndex_;                               // 0x10

        virtual void initialize();                      // iOS setup
        virtual int isEnd();
    };

    // DQ VI (iOS name)
    struct BattleTaskStealItem : SequentialTaskManager, BaseTask {
        int nextMessage_;                               // 0x94 set by BattleFinishTask
        BattleExecStealItem exec_;                      // 0x98
        BattleExecStealItem01 exec01_;                  // 0xAC

        virtual void initialize_user();
        virtual void terminate_user();
        virtual int isEnd();
    };
}
