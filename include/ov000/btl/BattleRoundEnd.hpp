#pragma once
#include <globaldefs.h>
#include "main/task/BaseTask.hpp"

namespace btl {
    // DQ VI (iOS name): a party member outside the carriage recovers at the end of the round (equipment)
    struct BattleRoundEndRecoveryTask : BaseTask {
        int playerIndex_;                               // 0x08

        virtual void initialize();                      // iOS setup
        virtual int isEnd();
    };

    // DQ VI (iOS name)
    struct BattleRoundEndRecovery : SequentialTaskManager, BaseTask {
        BattleRoundEndRecoveryTask task_[4];            // 0x94

        virtual void initialize_user();
        virtual void terminate_user();
        virtual int isEnd();
    };

    // DQ VI (iOS name): the Astoron (Kachi Kochi) of the party ends
    struct BattleRoundEndAstoron : BaseTask {
        virtual void initialize();                      // iOS setup
        virtual int isEnd();
        bool isEnable();
    };

    // DQ VI (iOS name)
    struct BattleRoundEnd : SequentialTaskManager, BaseTask {
        BattleRoundEndRecovery recovery_;               // 0x094
        BattleRoundEndAstoron astoron_;                 // 0x158

        virtual void initialize_user();
        virtual void terminate_user();
        virtual int isEnd();
    };
}
