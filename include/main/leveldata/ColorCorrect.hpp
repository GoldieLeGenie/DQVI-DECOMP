#pragma once
#include <globaldefs.h>
#include "main/data/ExcelBinaryData.hpp"

namespace dq6 {
namespace level {
    struct ColorCorrect {
        unsigned short floor;                       // 0x00
        unsigned char backcolor;                    // 0x02
        char byte_1;                                // 0x03
        unsigned char fog;                          // 0x04 FloorFog record (0: none)
        unsigned char clut;                         // 0x05 CLUTCode record
        unsigned char dummy1;                       // 0x06
        unsigned char dummy2;                       // 0x07

        static const char* filename_;
        static ExcelBinaryData binary_;
        static void* addr_;
        static dss::File::LoadSwitch loadSwitch_;
        static char dataRegion[0x1880];

        unsigned short getFloor();
        unsigned char getBackcolor();
        unsigned char getFog();
        unsigned char getClut();
        static void setup();
        static void cleanup();
        static ColorCorrect* getRecord(int index);
        static unsigned int getArraySize();
    };
}
}
