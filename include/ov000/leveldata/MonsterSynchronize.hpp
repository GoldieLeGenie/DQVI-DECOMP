#pragma once
#include <globaldefs.h>
#include "main/data/ExcelBinaryData.hpp"

namespace dq6 {
namespace level {
    // DQ VI (iOS name): monsters that move together (data/leveldata/dq6ds_monster_synchronize)
    struct MonsterSynchronize {
        unsigned short monster;                     // 0x00 monster that triggers it
        unsigned short action;                      // 0x02
        unsigned short monster1;                    // 0x04
        unsigned short monster2;                    // 0x06
        unsigned short anim2;                       // 0x08 animation of monster2
        unsigned char anim1;                        // 0x0A animation of monster1
        unsigned char pad;                          // 0x0B

        static const char* filename_;
        static ExcelBinaryData binary_;
        static void* addr_;
        static dss::File::LoadSwitch loadSwitch_;
        static char container_[0x144];

        static void setup();
        static void cleanup();
        static MonsterSynchronize* getRecord(int index);
        static unsigned int getArraySize();
    };
}
}
