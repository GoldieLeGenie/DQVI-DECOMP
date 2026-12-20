#pragma once
#include <globaldefs.h>
#include "main/status/UseActionParam.hpp"

namespace status
{
    struct CharacterStatus;

    // DQ VI (iOS status::BaseAction): the steps of an action, called by the battle and the menus
    struct BaseAction {
        static int executeTarget_;
        static int executeActor_;
        static int actionIndex_;
        static UseActionParam* useActionParam_;
        static int resultFlag_;

        static bool execAction(UseActionParam* useActionParam);
        static bool beforeMessage(UseActionParam* useActionParam);
        static bool execMessage(UseActionParam* useActionParam);
        static bool specialMessage(UseActionParam* useActionParam);
        static bool resultMessage(UseActionParam* useActionParam);
        static bool afterMessage(UseActionParam* useActionParam);
        static void startMessage(UseActionParam* useActionParam);
        static void finishMessage(UseActionParam* useActionParam);
        static bool finishMessage2(UseActionParam* useActionParam);
        static void execBeforeActionForActor();
        static void execExecuteActionForActor();
        static void execExecuteActionForTarget();
        static bool execResultAction();
        static void execActionAfterForTarget();
        static void execActionAfterForActor();
        static void execActionStartForActor();
        static void execActionFinishForActor();
        static bool execActionFinishForActor2();
    };
} // namespace status
