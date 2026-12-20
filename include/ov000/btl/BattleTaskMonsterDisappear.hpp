#pragma once
#include <globaldefs.h>
#include "main/task/BaseTask.hpp"

namespace btl {
    // DQ VI (iOS name): "the monsters disappeared" message at the end of the battle
    struct BattleTaskMonsterDisappear00 : BaseTask {
        int nextMessage_;                               // 0x08 another victory message follows: the cursor stays

        virtual void initialize();                      // iOS setup
        virtual int isEnd();
    };

    // DQ VI (iOS name)
    struct BattleTaskMonsterDisappear : SequentialTaskManager, BaseTask {
        int nextMessage_;                               // 0x94 set by BattleFinishTask
        BattleTaskMonsterDisappear00 task00_;           // 0x98

        virtual void initialize_user();
        virtual void terminate_user();
        virtual int isEnd();
    };

    extern BattleTaskMonsterDisappear g_BattleTaskMonsterDisappear;
}
