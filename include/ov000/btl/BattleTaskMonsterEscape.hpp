#pragma once
#include <globaldefs.h>
#include "main/task/BaseTask.hpp"

namespace btl {
    // DQ VI (iOS name): "the monsters ran away" message at the end of the battle
    struct BattleTaskMonsterEscape00 : BaseTask {
        virtual void initialize();                      // iOS setup
        virtual int isEnd();
    };

    // DQ VI (iOS name)
    struct BattleTaskMonsterEscape : SequentialTaskManager, BaseTask {
        BattleTaskMonsterEscape00 task00_;              // 0x94

        virtual void initialize_user();
        virtual void terminate_user();
        virtual int isEnd();
    };

    extern BattleTaskMonsterEscape g_BattleTaskMonsterEscape;
}
