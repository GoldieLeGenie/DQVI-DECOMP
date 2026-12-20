#pragma once
#include <globaldefs.h>
#include "main/task/BaseTask.hpp"

namespace btl {
    // "<player> comes to the front": one task per front slot
    struct BattleTaskReorder00 : BaseTask {
        int playerIndex_;                               // 0x08

        virtual void initialize();                      // iOS setup
        virtual int isEnd();
    };

    struct BattleTaskReorder01 : BaseTask {
        int playerIndex_;                               // 0x08

        virtual void initialize();                      // iOS setup
        virtual int isEnd();
    };

    struct BattleTaskReorder02 : BaseTask {
        int playerIndex_;                               // 0x08

        virtual void initialize();                      // iOS setup
        virtual int isEnd();
    };

    struct BattleTaskReorder03 : BaseTask {
        int playerIndex_;                               // 0x08

        virtual void initialize();                      // iOS setup
        virtual int isEnd();
    };

    // DQ VI (iOS name): the party is reordered when the front members fall
    struct BattleTaskReorder : SequentialTaskManager {
        BattleTaskReorder00 reorder00_;                 // 0x8C
        BattleTaskReorder01 reorder01_;                 // 0x98
        BattleTaskReorder02 reorder02_;                 // 0xA4
        BattleTaskReorder03 reorder03_;                 // 0xB0

        BattleTaskReorder() {}
        virtual void initialize_user();
        virtual void terminate_user();
    };

    extern BattleTaskReorder g_BattleTaskReorder;
}
