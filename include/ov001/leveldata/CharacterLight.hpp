#pragma once
#include <globaldefs.h>
#include "main/data/ExcelBinaryData.hpp"

namespace dq6 {
namespace level {
    // DQ VI: dq6ds_chara_light.dat (data in ov001): light of a 3D town character (TownModelDraw::setup)
    struct CharacterLight {
        int vx;                                     // 0x00 light vector
        int vy;                                     // 0x04
        int vz;                                     // 0x08
        unsigned short charaIndex;                  // 0x0C
        unsigned char r;                            // 0x0E light color
        unsigned char g;                            // 0x0F
        unsigned char b;                            // 0x10
        unsigned char light;                        // 0x11 light number

        static const char* filename_;
        static ExcelBinaryData binary_;
        static void* addr_;
        static dss::File::LoadSwitch loadSwitch_;

        static void setup();
        static void cleanup();
        static CharacterLight* getRecord(int index);
    };
}
}
