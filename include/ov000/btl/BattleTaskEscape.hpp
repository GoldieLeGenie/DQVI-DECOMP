#pragma once
#include <globaldefs.h>
#include "main/task/BaseTask.hpp"

namespace btl {
    // DQ VI (iOS name): "the party ran away" message (or "but it could not escape")
    struct BattleTaskEscape00 : BaseTask {
        virtual void initialize();                      // iOS setup
        virtual int isEnd();
    };

    // DQ VI (iOS name): the party runs away
    struct BattleTaskEscape : SequentialTaskManager {
        BattleTaskEscape00 task00_;                     // 0x8C

        BattleTaskEscape() {}
        virtual void initialize_user();
        virtual void terminate_user();
    };

    extern BattleTaskEscape g_BattleTaskEscape;
}
