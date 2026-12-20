#pragma once
#include <globaldefs.h>
#include "main/data/ExcelBinaryData.hpp"

namespace dq6 {
namespace level {
    // DQ VI (iOS name): monster transformations shown in battle
    struct MonsterTransform {
        unsigned short sound;                       // 0x00
        unsigned short unused02;                      // 0x02
        unsigned short effect;                      // 0x04
        unsigned short camera;                      // 0x06
        unsigned short camera2;                     // 0x08
        unsigned short monster;                     // 0x0A split monster id (m%03d)
        unsigned short effectFrame;                 // 0x0C
        unsigned short soundFrame;                  // 0x0E

        static const char* filename_;
        static ExcelBinaryData binary_;
        static void* addr_;
        static dss::File::LoadSwitch loadSwitch_;
        static char container_[0x50];

        static void setup();
        static void cleanup();
        static MonsterTransform* getRecord(int index);
        static unsigned int getArraySize();
    };
}
}
