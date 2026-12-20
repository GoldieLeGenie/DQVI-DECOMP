#pragma once
#include <globaldefs.h>
#include "main/task/BaseTask.hpp"

namespace btl {
    // DQ VI (iOS names): the tasks at the start of a battle (encounter message, first attack, monster status).
    struct BattleTaskEncount00 : BaseTask {
        virtual void initialize();                      // iOS setup
        virtual int isEnd();
    };

    struct BattleTaskEncount : SequentialTaskManager, BaseTask {
        BattleTaskEncount00 encount00_;                 // 0x94

        BattleTaskEncount() {}
        virtual void initialize_user();
        virtual void terminate_user();
        virtual int isEnd();
    };

    extern BattleTaskEncount g_BattleTaskEncount;

    struct BattleExecFirstAttack : BaseTask {
        int messageShown_;                                     // 0x08 1: a first attack message is shown

        virtual void initialize();                      // iOS setup
        virtual int isEnd();
    };

    struct BattleTaskFirstAttack : SequentialTaskManager, BaseTask {
        BattleExecFirstAttack exec_;                    // 0x94

        BattleTaskFirstAttack() {}
        virtual void initialize_user();
        virtual void terminate_user();
        virtual int isEnd();
    };

    // "<monster> is asleep": the monsters asleep when the battle starts
    struct BattleExecStatus : BaseTask {
        int message_;                                   // 0x08 a message was opened
        int count_;                                     // 0x0C monster count
        int index_;                                     // 0x10 next monster of the group
        int group_;                                     // 0x14 next group
        int end_;                                       // 0x18 the "all asleep" message was shown

        virtual void initialize();                      // iOS setup
        virtual int isEnd();
        void setupLast();
        bool isNext();
    };

    struct BattleTaskStatus : SequentialTaskManager, BaseTask {
        BattleExecStatus exec_;                         // 0x94

        virtual void initialize_user();
        virtual void terminate_user();
        virtual int isEnd();
    };
}
