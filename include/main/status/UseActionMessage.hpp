#pragma once 
#include <globaldefs.h>
#include "GameInfo.hpp"

namespace status
{
    struct UseActionMessage {
        int beforeMessage_[2];                  // 0x00
        int execMessage_[4];                    // 0x08
        int spclMessage_[2];                    // 0x18
        int resultMessage_[2];                  // 0x20
        int addMessage_[2];                     // 0x28
        int startMessage_[2];                   // 0x30 DQ VI (BattleMessage::setStartMessage)
        int finishMessage_[2];                  // 0x38 DQ VI (BattleMessage::setFinishMessage)
        int execMessageCount_;                  // 0x40 DQ VI: messages added after execMessage_ (ActionMessageSetup)
        int spclMessageCount_;                  // 0x44 DQ VI: the special messages added by addSpclMessage

        static int execMessageEnable_;          // getExecMessage returns 0 while off
        static int resultMessageEnable_;        // getResultMessage returns 0 while off
        UseActionMessage() { clear(); }
        void clear();
        void setExecMessage(int index, int message);
        int getExecMessage(int index);
        void setResultMessage(int index, int message);
        int getResultMessage(int index);
        void setAddMessage(int index, int message);
        int getAddMessage(int index);
        void setSpclMessage(int index, int message);
        void addSpclMessage(int message);       // DQ VI
        void setBeforeMessage(int index, int message);
    };
} // namespace status
