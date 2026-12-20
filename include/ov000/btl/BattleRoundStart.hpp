#pragma once
#include <globaldefs.h>
#include "main/task/BaseTask.hpp"

namespace btl {
    // DQ VI (iOS name): a monster called by another one (Nakamayobi) joins the battle
    struct BattleTaskCallFriend : BaseTask {
        virtual void initialize();                      // iOS setup
        virtual int isEnd();
    };

    // DQ VI (iOS name)
    struct BattleRoundStart : SequentialTaskManager, BaseTask {
        BattleTaskCallFriend callFriend_;               // 0x94

        virtual void initialize_user();
        virtual void terminate_user();
        virtual int isEnd();
    };
}
