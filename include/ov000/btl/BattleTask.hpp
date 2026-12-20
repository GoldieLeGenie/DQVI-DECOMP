#pragma once
#include <globaldefs.h>
#include "main/task/BaseTask.hpp"
#include "ov000/btl/BattleFinishTask.hpp"
#include "ov000/btl/BattleRound.hpp"
#include "ov000/btl/BattleStartTask.hpp"

namespace btl {
    // DQ VI: the tasks of BattleRoot, run by taskManager_ (ids in the comments). iOS names: StartTask, RoundTask,
    // BattleEndTask, PartyReorderTask, TimeReverseTask, TimeReverseEndTask, EscapeTask; the others keep their DQ V names.
    // This declaration order gives the vtable order of the ROM (mwcc heap sorts the vtables).

    // 1: waits 3 frames, then StartTask
    struct EncountTask : BaseTask {
        int count_;                                     // 0x08

        virtual void initialize();
        virtual void terminate();
        virtual void execute();
    };

    // 3
    struct CommandTask : BaseTask {
        virtual void initialize();
        virtual void terminate();
        virtual void execute();
    };

    // 17: the party cannot act at the start
    struct FirstReorderTask : BaseTask {
        virtual void initialize();
        virtual void terminate();
        virtual void execute();
    };

    // 6: victory messages (BattleFinishTask)
    struct BattleEndTask : BaseTask {
        BattleFinishTask finishTask_;                   // 0x008

        virtual void initialize();
        virtual void terminate();
        virtual void execute();
    };

    // 5
    struct RoundEndTask : BaseTask {
        virtual void initialize();
        virtual void terminate();
        virtual void execute();
    };

    // 7: encounter messages, first attack, sleep (BattleStartTask)
    struct StartTask : BaseTask {
        BattleStartTask startTask_;                     // 0x008
        int unused_328;                                    // 0x328

        virtual void initialize();
        virtual void terminate();
        virtual void execute();
    };

    // 4
    struct RoundTask : BaseTask {
        int waitFlag_;                                  // 0x08
        BattleRound round_;                             // 0x0C

        virtual void initialize();
        virtual void terminate();
        virtual void execute();
    };

    // 9
    struct ExitWaitTask : BaseTask {
        virtual void initialize();
        virtual void terminate();
        virtual void execute();
    };

    // 8
    struct ExitTask : BaseTask {
        virtual void initialize();
        virtual void terminate();
        virtual void execute();
    };

    // 10
    struct PartyReorderTask : BaseTask {
        virtual void initialize();
        virtual void terminate();
        virtual void execute();
    };

    // 11
    struct DemolitionTask : BaseTask {
        virtual void initialize();
        virtual void terminate();
        virtual void execute();
    };

    // 13
    struct TimeReverseTask : BaseTask {
        int count_;                                     // 0x08

        virtual void initialize();
        virtual void terminate();
        virtual void execute();
    };

    // 14: the battle starts again
    struct TimeReverseEndTask : BaseTask {
        virtual void initialize();
        virtual void terminate();
        virtual void execute();
    };

    // 15
    struct EscapeTask : BaseTask {
        virtual void initialize();
        virtual void terminate();
        virtual void execute();
    };
}
