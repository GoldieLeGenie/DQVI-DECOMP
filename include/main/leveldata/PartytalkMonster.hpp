#pragma once
#include <globaldefs.h>
#include "main/data/ExcelBinaryData.hpp"

namespace dq6 {
namespace level {
    // DQ VI: the record layout differs from DQ V's; only the fields read by PartyTalk::getPartyTalk are known
    struct PartytalkMonster {
        unsigned long preMessage;                       // 0x00
        unsigned long message;                      // 0x04
        char monster;                               // 0x08 the player index of the monster that talks

        static const char* filename_;
        static ExcelBinaryData binary_;
        static void* addr_;
        static dss::File::LoadSwitch loadSwitch_;

        static void setup();
        static void cleanup();
        unsigned long getMessage();
        char getMonster();
        static unsigned int getArraySize();
        static PartytalkMonster* getRecord(int index);
    };
}
}
