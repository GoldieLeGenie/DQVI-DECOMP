#pragma once
#include <globaldefs.h>
#include "main/task/BaseTask.hpp"

namespace status {
    struct UseActionParam;
}

namespace action
{
    // DQ VI (iOS action::ActionMessage): the messages of an action step (NormalMessage outside the battle)
    struct ActionMessage {
        virtual int setBeforeMessage(status::UseActionParam& useActionParam) = 0;
        virtual int setExecMessage(status::UseActionParam& useActionParam) = 0;
        virtual int setSpecialMessage(status::UseActionParam& useActionParam, int currentTarget) = 0;
        virtual int setResultMessage(status::UseActionParam& useActionParam, int currentTarget) = 0;
        virtual int setAfterMessage(status::UseActionParam& useActionParam, int currentTarget) = 0;
        virtual int setStartMessage(status::UseActionParam& useActionParam) = 0;
        virtual int setFinishMessage(status::UseActionParam& useActionParam) = 0;
    };

    // DQ VI (iOS action::ActionFlow): the state shared by the action steps
    struct ActionFlow : BaseTask {
        static int actionFlowState_;
        static int actionFlowUpdate_;
        static ActionMessage* actionMessage_;
        static status::UseActionParam* useActionParam_;

        ActionFlow();
        ~ActionFlow();
        static status::UseActionParam* getUseActionParam();
        static void setActionMessage(ActionMessage* actionMessage);
        static void setUseActionParam(status::UseActionParam* useActionParam);
    };

    // DQ VI (iOS action::Base*): one step of an action; the Normal* and Battle* classes add the menu or battle part
    struct BaseAfterMessage : ActionFlow {
        virtual void initialize();
        virtual void initializeExt();
        virtual void terminate();
        virtual void terminateExt();
        virtual void execute();
        virtual void executeExt();
        virtual int isEnd();
    };

    struct BaseBeforeMessage : ActionFlow {
        int result_;                                // 0x08 BaseAction::beforeMessage

        virtual void initialize();
        virtual void initializeExt();
        virtual void terminate();
        virtual void terminateExt();
        virtual void execute();
        virtual void executeExt();
        virtual int isEnd();
    };

    struct BaseExecAction : ActionFlow {
        int result_;                                // 0x08 BaseAction::execAction

        virtual void initialize();
        virtual void initializeExt();
        virtual void terminate();
        virtual void terminateExt();
        virtual void execute();
        virtual void executeExt();
        virtual int isEnd();
    };

    struct BaseExecMessage : ActionFlow {
        int result_;                                // 0x08 BaseAction::execMessage

        virtual void initialize();
        virtual void initializeExt();
        virtual void terminate();
        virtual void terminateExt();
        virtual void execute();
        virtual void executeExt();
        virtual int isEnd();
    };

    struct BaseResultMessage : ActionFlow {
        virtual void initialize();
        virtual void initializeExt();
        virtual void terminate();
        virtual void terminateExt();
        virtual void execute();
        virtual void executeExt();
        virtual int isEnd();
    };

    struct BaseSpecialMessage : ActionFlow {
        virtual void initialize();
        virtual void initializeExt();
        virtual void terminate();
        virtual void terminateExt();
        virtual void execute();
        virtual void executeExt();
        virtual int isEnd();
    };
    // DQ VI (iOS action::Battle*): the battle part of the action steps (sounds, animations, battle messages)
    struct BattleAfterMessage : BaseAfterMessage {
        int message_;                               // 0x08

        virtual void initializeExt();
        virtual void terminateExt();
        virtual void executeExt();
        virtual int isEnd();
    };

    struct BattleBeforeMessage : BaseBeforeMessage {
        int message_;                               // 0x0C

        virtual void initializeExt();
        virtual void terminateExt();
        virtual void executeExt();
        virtual int isEnd();
        bool isMultipleAnimationEnd();
    };

    struct BattleExecAction : BaseExecAction {
        virtual void initializeExt();
        virtual void terminateExt();
        virtual void executeExt();
        virtual int isEnd();
    };

    struct BattleExecFinish : ActionFlow {
        int result_;                                // 0x08 BaseAction::finishMessage2

        virtual void initialize();
        virtual void terminate();
        virtual int isEnd();
    };

    struct BattleExecMessage : BaseExecMessage {
        int message_;                               // 0x0C
        int wait_;                                  // 0x10 set for action 0xcb until the monster animation is done

        virtual void initializeExt();
        virtual void terminateExt();
        virtual void executeExt();
        virtual int isEnd();
        bool checkCommonExec(status::UseActionParam& useActionParam);
    };

    struct BattleResultMessage : BaseResultMessage {
        int message_;                               // 0x08
        int unused_0c;                                 // 0x0C
        int wait_;                                  // 0x10 frames to wait after the message

        virtual void initializeExt();
        virtual void terminateExt();
        virtual void executeExt();
        virtual int isEnd();
    };

    struct BattleSpecialMessage : BaseSpecialMessage {
        int message_;                               // 0x08
        int count_;                                 // 0x0C frames since the start (the critical sound at 4)

        virtual void initializeExt();
        virtual void terminateExt();
        virtual void executeExt();
        virtual int isEnd();
    };
    // DQ VI (iOS action::Normal*): the menu part of the action steps (field spells, items used from the menu)
    struct NormalAfterMessage : BaseAfterMessage {
        int message_;                               // 0x08

        virtual void initializeExt();
        virtual void terminateExt();
        virtual void executeExt();
        virtual int isEnd();
    };

    struct NormalBeforeMessage : BaseBeforeMessage {
        int message_;                               // 0x0C

        virtual void initializeExt();
        virtual void terminateExt();
        virtual void executeExt();
        virtual int isEnd();
    };

    struct NormalExecAction : BaseExecAction {
        virtual void initializeExt();
        virtual void terminateExt();
        virtual void executeExt();
        virtual int isEnd();
    };

    struct NormalExecMessage : BaseExecMessage {
        int message_;                               // 0x0C
        int started_;                               // 0x10 set by initializeExt, keeps actionFlowState_ for one isEnd

        virtual void initializeExt();
        virtual void terminateExt();
        virtual void executeExt();
        virtual int isEnd();
    };

    struct NormalResultMessage : BaseResultMessage {
        int message_;                               // 0x08
        int unused_0c;                                 // 0x0C
        int unused_10;                                 // 0x10
        int started_;                               // 0x14 set by initializeExt, keeps actionFlowState_ for one isEnd

        virtual void initializeExt();
        virtual void terminateExt();
        virtual void executeExt();
        virtual int isEnd();
    };

    struct NormalSpecialMessage : BaseSpecialMessage {
        int message_;                               // 0x08

        virtual void initializeExt();
        virtual void terminateExt();
        virtual void executeExt();
        virtual int isEnd();
    };
} // namespace action
