#pragma once
#include <globaldefs.h>
#include "main/task/BaseTask.hpp"

namespace btl {
    // DQ VI (iOS name): "the party was wiped out" message
    struct BattleTaskDemolition00 : BaseTask {
        virtual void initialize();                      // iOS setup
        virtual int isEnd();
    };

    // DQ VI (iOS name)
    struct BattleTaskDemolition : SequentialTaskManager {
        BattleTaskDemolition00 task00_;                 // 0x8C

        BattleTaskDemolition() {}
        virtual void initialize_user();
        virtual void terminate_user();
    };

    extern BattleTaskDemolition g_BattleTaskDemolition;
}
