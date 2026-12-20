#pragma once
#include <globaldefs.h>
#include "main/data/ExcelBinaryData.hpp"

namespace dq6 {
namespace level {
    // DQ VI: dq6ds_mirror_rect.dat (data in ov001): area reflected by a mirror
    struct MirrorRect {
        int left;                                   // 0x00
        int top;                                    // 0x04 negated z
        int right;                                  // 0x08
        int bottom;                                 // 0x0C negated z
        int mirrorZ;                                // 0x10 negated z of the mirror plane
        unsigned short mapNameId;                   // 0x14
        unsigned short areaFlag;                    // 0x16 hidden once this area flag is set

        static const char* filename_;
        static ExcelBinaryData binary_;
        static void* addr_;
        static dss::File::LoadSwitch loadSwitch_;

        static void setup();
        static void cleanup();
        static MirrorRect* getRecord(int index);
    };
}
}
