#pragma once
#include <globaldefs.h>
#include "main/action/ActionTask.hpp"

namespace status {
    struct UseActionParam;
}

namespace btl {
    // DQ VI (iOS btl::BattleMessage, main): the battle messages of the action steps
    struct BattleMessage : action::ActionMessage {
        static void setMessage(int mes0, int mes1, int mes2, int mes3, bool seqNum);
        static void setMessageBattleEnd(int mes0, int mes1, int mes2, int mes3, bool seqNum);   // the victory window
        static void setMessageNoSeqNum(int mes0, int mes1, int mes2, int mes3, int mes4, int mes5, int mes6, int mes7);
        virtual int setBeforeMessage(status::UseActionParam& useActionParam);
        virtual int setExecMessage(status::UseActionParam& useActionParam);
        virtual int setSpecialMessage(status::UseActionParam& useActionParam, int currentTarget);
        virtual int setResultMessage(status::UseActionParam& useActionParam, int currentTarget);
        virtual int setAfterMessage(status::UseActionParam& useActionParam, int currentTarget);
        virtual int setStartMessage(status::UseActionParam& useActionParam);
        virtual int setFinishMessage(status::UseActionParam& useActionParam);
        static void setShakeMessage(status::UseActionParam& useActionParam, int currentTarget);
        static void openEncountMessage();
        static void addEncountMessage(int message);
    };
}
