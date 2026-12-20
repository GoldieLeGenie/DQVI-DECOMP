#pragma once
#include <globaldefs.h>
#include "GameInfo.hpp"
#include "main/status/UseActionMessage.hpp"

namespace status
{
    struct CharacterStatus;
    struct UseActionParam;

    // DQ VI: the iOS name is ActionMessageSetup (DQ V: ActionMessage)
    struct ActionMessageSetup {
        static int instantDeath_;

        static void setBeforeMessage(int actionIndex, UseActionMessage& useActionMessage);
        static void setExecMessage(int actionIndex, UseActionMessage& useActionMessage, bool add);
        static void setResultMessage(int actionIndex, CharacterStatus& characterStatus, UseActionMessage& useActionMessage, int result);
        static int getBeforeMessage(int actionIndex, int index);
        static int getExecMessage(int actionIndex, int index);
        static int getExecSuccessMessage(int actionIndex);
        static int getExecFailedMessage(int actionIndex);
        static int getResultMessage(int actionIndex, CharacterType type, int result);
        static int getResultSuccessMessage(int actionIndex, CharacterType type);
        static int getResultFailedMessage(int actionIndex, CharacterType type);
        static int getFinishMessage(int actionIndex);
        static void setSpecialMessage(UseActionMessage& useActionMessage, int mes0, int mes1, int mes2, int mes3);
        static void setExecMessage(UseActionMessage& useActionMessage, int mes0, int mes1, int mes2, int mes3);
        static void setResultMessage(UseActionMessage& useActionMessage, int mes0, int mes1);
        static void setAddMessage(UseActionMessage& useActionMessage, int mes0, int mes1);
        static void setMessageNotEnoughMp(int actionIndex, UseActionMessage& useActionMessage);
        static void setExecSuccessMessage(int actionIndex, UseActionMessage& useActionMessage);
    };
} // namespace status
