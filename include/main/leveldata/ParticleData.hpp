#pragma once
#include <globaldefs.h>
#include "main/data/ExcelBinaryData.hpp"

namespace dq6 {
namespace level {
    struct ParticleData {
        int maxScale;                               // 0x00
        int minScale;                               // 0x04
        int baseVelocityX;                          // 0x08
        int baseVelocityY;                          // 0x0C
        int baseVelocityZ;                          // 0x10
        int offsetVelocityX;                        // 0x14
        int offsetVelocityY;                        // 0x18
        int offsetVelocityZ;                        // 0x1C
        unsigned short unk20;                       // 0x20
        unsigned short yRange;                      // 0x22
        unsigned short unk24;                       // 0x24
        unsigned char count;                        // 0x26
        char texture[12];                           // 0x27 texture name in data/particle
        char bits;                                  // 0x33 animation count - 1 (bits 0-2), pattern count - 1 (bits 3-5)

        static const char* filename_;
        static ExcelBinaryData binary_;
        static void* addr_;
        static dss::File::LoadSwitch loadSwitch_;
        static char dataRegion[104];
        static void setup();
    };
}
}
