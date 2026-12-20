#pragma once
#include <globaldefs.h>

namespace status
{
    struct UseActionParam;

    // DQ VI (iOS ActionExecMessage): fills the messages of the current target of an action
    struct ActionExecMessage {
        static void execActionBeforeMessage(UseActionParam* useActionParam);
        static void execActionExecFailedMessage(UseActionParam* useActionParam);
        static void execActionExecMessage(UseActionParam* useActionParam);
        static void execActionSpecialMessage(UseActionParam* useActionParam);
        static void execActionResultMessage(UseActionParam* useActionParam, int result);   // DS: int (iOS: bool)
        static void execActionAfterMessage(UseActionParam* useActionParam);
        static void execActionStartMessage(UseActionParam* useActionParam);
        static void execActionFinishMessage(UseActionParam* useActionParam);
        static void execActionResultMessageOverWrite(UseActionParam* useActionParam);
    };
} // namespace status
