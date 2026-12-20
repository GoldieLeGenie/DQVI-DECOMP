#pragma once
#include <globaldefs.h>
#include "main/data/ExcelBinaryData.hpp"

namespace dq6 {
namespace level {
    // DQ VI: dq6ds_mirror_image.dat (data in ov001): image drawn in the mirror for a character
    struct MirrorImage {
        unsigned short charaIndex;                  // 0x00
        unsigned short mirrorIndex;                 // 0x02 chara index used in the mirror

        static const char* filename_;
        static ExcelBinaryData binary_;
        static void* addr_;
        static dss::File::LoadSwitch loadSwitch_;

        static void setup();
        static void cleanup();
        static MirrorImage* getRecord(int index);
    };
}
}
