#pragma once
#include <globaldefs.h>
#include "main/action/ActionTask.hpp"
#include "ov000/btl/BattleMessage.hpp"

namespace action
{
    // DQ VI (iOS action::BattleExecStart): the first task of a battle action
    struct BattleExecStart : ActionFlow {
        int message_;                               // 0x08 setStartMessage

        virtual void initialize();
        virtual void terminate();
        virtual int isEnd();
    };

    // DQ VI (iOS action::BattleExecDummy): the last task, kept to know when the turn ends (isTurnEnd)
    struct BattleExecDummy : ActionFlow {
        int end_;                                   // 0x08

        BattleExecDummy() { end_ = 0; }
        virtual void initialize();
        virtual void terminate();
        virtual int isEnd();
    };

    // DQ VI (iOS action::BaseResultAction / BattleResultAction)
    struct BaseResultAction : ActionFlow {
        virtual void initialize();
        virtual void initializeExt();
        virtual void terminate();
        virtual void terminateExt();
        virtual void execute();
        virtual void executeExt();
        virtual int isEnd();
    };

    struct BattleResultAction : BaseResultAction {
        virtual void initializeExt();
        virtual void terminateExt();
        virtual void executeExt();
    };

    // DQ VI (iOS action::BattleActionFlowExecOneTask): the steps of the action on one target
    struct BattleActionFlowExecOneTask : SequentialTaskManager, BaseTask {
        BattleExecAction execAction_;               // 0x94
        BattleBeforeMessage beforeMessage_;         // 0xA0
        BattleExecMessage execMessage_;             // 0xB0
        BattleResultAction resultAction_;           // 0xC4
        BattleSpecialMessage specialMessage_;       // 0xCC
        BattleResultMessage resultMessage_;         // 0xDC
        BattleAfterMessage afterMessage_;           // 0xF0
        int targetAction_;                          // 0xFC an action added on the target is running (ActionExecAdd::isTargetAction)

        static status::UseActionParam* useActionParam_;

        virtual void initialize_user();
        virtual void terminate_user();
        virtual void interruptResister(int index);
        virtual int isEnd();
        static void setUseActionParam(status::UseActionParam* useActionParam);
    };

    // DQ VI (iOS action::BattleActionTarget): runs the action on each target
    struct BattleActionTarget : SequentialTaskManager, BaseTask {
        BattleActionFlowExecOneTask oneTask_[18];   // 0x94 one per target
        static status::UseActionParam* useActionParam_;

        virtual void initialize_user();
        virtual void terminate_user();
        virtual void interruptTaskEnd();
        virtual int isEnd();
    };

    // DQ VI (iOS action::BattleActionActor): runs the actions of the actor (double and multiple actions)
    struct BattleActionActor : SequentialTaskManager, BaseTask {
        BattleActionTarget target_;                 // 0x94

        static status::UseActionParam* useActionParam_;

        virtual void initialize_user();
        virtual void terminate_user();
        virtual void interruptResister(int index);
        virtual void interruptTaskEnd();
        virtual int isEnd();
    };

    // DQ VI (iOS action::BattleActionFlowManager): runs a battle action
    struct BattleActionFlowManager : SequentialTaskManager {
        BattleActionActor actor_;                   // 0x008C (its target_ holds the 18 BattleActionFlowExecOneTask)
        BattleExecStart start_;                     // 0x13B4
        BattleExecFinish finish_;                   // 0x13C0
        BattleExecDummy dummy_;                     // 0x13CC
        btl::BattleMessage message_;                // 0x13D8

        static BattleActionFlowManager* getSingleton();
        virtual void initialize_user();
        virtual void terminate_user();
        void setup(status::UseActionParam* useActionParam);
        virtual void interruptResister(int index);
        bool isTurnEnd();
    };
    // DQ VI (iOS action::NormalActionFlowExecOneTask): the steps of an action outside the battle, on one target
    struct NormalActionFlowExecOneTask : SequentialTaskManager, BaseTask {
        NormalExecAction execAction_;               // 0x94
        NormalBeforeMessage beforeMessage_;         // 0xA0
        NormalExecMessage execMessage_;             // 0xB0
        NormalSpecialMessage specialMessage_;       // 0xC4
        NormalResultMessage resultMessage_;         // 0xD0
        NormalAfterMessage afterMessage_;           // 0xE8

        virtual void initialize_user();
        virtual void terminate_user();
        virtual int isEnd();
        static void setUseActionParam(status::UseActionParam* useActionParam);
    };
} // namespace action
