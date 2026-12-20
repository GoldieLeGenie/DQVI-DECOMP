#pragma once
#include <globaldefs.h>
#include "main/task/BaseTask.hpp"
#include "main/action/ActionTask.hpp"
#include "main/action/BattleActionFlow.hpp"

namespace status {
    struct UseActionParam;
}

namespace action
{
    // DQ VI (iOS action::NormalMessage): the messages of the actions outside the battle
    struct NormalMessage : ActionMessage {
        static int messageExec_;                    // set by setMessage (PartyStatusMantan::isUpdate)
        static int disableCursor_;                  // the next setMessage disables the message cursor once
        static int openMenu_;                       // the menu message window is open (openMenuOnce_)
        static int openMenuOnce_;                   // open the menu message window once and restart it after
        static int enable_;                         // 1

        static void setOpenMenuOnce(bool flag);
        static void setMessage(int message0, int message1, int message2, int message3);   // a message serial or a text
        virtual int setBeforeMessage(status::UseActionParam& useActionParam);
        virtual int setExecMessage(status::UseActionParam& useActionParam);
        virtual int setSpecialMessage(status::UseActionParam& useActionParam, int currentTarget);
        virtual int setResultMessage(status::UseActionParam& useActionParam, int currentTarget);
        virtual int setAfterMessage(status::UseActionParam& useActionParam, int currentTarget);
        virtual int setStartMessage(status::UseActionParam& useActionParam);
        virtual int setFinishMessage(status::UseActionParam& useActionParam);
    };
    // DQ VI (iOS action::NormalActionFlowExecAll): runs the action on each target
    struct NormalActionFlowExecAll : SequentialTaskManager, BaseTask {
        NormalActionFlowExecOneTask oneTask_[18];   // 0x94 one per target

        static status::UseActionParam* useActionParam_;

        virtual void initialize_user();
        virtual void terminate_user();
        virtual int isEnd();
    };

    // DQ VI (iOS action::NormalActionFlowManager): runs an action outside the battle (field spells)
    struct NormalActionFlowManager : SequentialTaskManager {
        NormalActionFlowExecAll execAll_;           // 0x008C
        NormalMessage message_;                     // 0x1248

        static NormalActionFlowManager* getSingleton();
        virtual void initialize_user();
        virtual void terminate_user();
        void setup(status::UseActionParam* useActionParam);
    };
} // namespace action

