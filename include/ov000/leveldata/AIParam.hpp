#pragma once
#include <globaldefs.h>
#include "main/data/ExcelBinaryData.hpp"

namespace dq6 {
namespace level {
    // DQ VI (iOS name): monster AI parameters (data/leveldata/dq6ds_ai.dat)
    struct AIParam {
        unsigned short id;                          // 0x00
        unsigned short unused02;                      // 0x02
        unsigned short priority[4];                 // 0x04 AutoActionParam::getPriorityValue (bossFlag_ 1-4)
        unsigned char damage[5];                    // 0x0C AutoActionParam::getDamageValue (bossFlag_ 0-4)
        unsigned char condition1Normal;             // 0x11 first assist condition (AutoActionParam::enemyType_ 2)
        unsigned char condition1Event;              // 0x12 (enemy type 0)
        unsigned char condition1Heavy;              // 0x13 (enemy type 1)
        unsigned char condition2Normal;             // 0x14 second assist condition
        unsigned char condition2Event;              // 0x15
        unsigned char condition2Heavy;              // 0x16
        char flag_17;                               // 0x17 1 mp zero, 2 base condition only, 8 no mp zero

        char getMpZero() { return flag_17 & 0x1; }
        char getBaseConditionOnly() { return (flag_17 & 0x2) >> 1; }
        char getNoMpZero() { return (flag_17 & 0x8) >> 3; }

        static const char* filename_;
        static ExcelBinaryData binary_;
        static void* addr_;
        static dss::File::LoadSwitch loadSwitch_;
        static char container_[0xb70];

        static void setup();
        static void cleanup();
        static AIParam* getRecord(int index);
        static unsigned int getArraySize();
    };
}
}
