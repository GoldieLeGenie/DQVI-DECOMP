#pragma once
#include <globaldefs.h>
#include "main/task/BaseTask.hpp"

namespace btl {
    // DQ VI (iOS name): runs the actors of the round one after the other
    struct BattleRoundExecute : SequentialTaskManager, BaseTask {
        enum Mode {
            ModeNormal = 0,
            ModeRecovery = 1,                           // BattleActorManager::selectRecoveryActor
            ModeVenom = 2,                              // BattleActorManager::selectVenomActor
        };

        int mode_;                                      // 0x94

        virtual void initialize_user();
        virtual void terminate_user();
        virtual void initialize();                      // iOS setup
        virtual void terminate();                       // iOS cleanup
        virtual void interruptTaskEnd();
        int isTurnEnd();
        virtual void execute();
        virtual int isEnd();
    };
}
