#pragma once
#include <globaldefs.h>
#include "main/task/BaseTask.hpp"

namespace btl {
    // DQ VI (iOS name): chooses the actors of the round and their order, then runs the actor manager in 4 slots
    struct BattleRoundSetup : SequentialTaskManager, BaseTask {
        virtual void initialize_user();
        virtual void terminate_user();
        virtual void initialize();                      // iOS setup
        virtual void terminate();                       // iOS cleanup
        virtual void execute();
        virtual int isEnd();
    };
}
