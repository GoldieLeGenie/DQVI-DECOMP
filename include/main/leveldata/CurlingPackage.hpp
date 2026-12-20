#pragma once
#include <globaldefs.h>
#include "main/data/ExcelBinaryData.hpp"

namespace dq6 {
namespace level {
    // DQ VI: dq6ds_curling_package.dat, the slime curling of each map (data in ov001)
    struct CurlingPackage {
        unsigned short mapNameId;                   // 0x00
        unsigned char unused02[2];                    // 0x02
        signed char flags;                          // 0x04 bits 5-7: number of stages

        int getStageCount() { return (signed char)((flags & 0xE0) >> 5); }

        static const char* filename_;
        static ExcelBinaryData binary_;
        static void* addr_;
        static dss::File::LoadSwitch loadSwitch_;
        static char dataRegion[0x38];

        static void setup();
        static void cleanup();
        static CurlingPackage* getRecord(int index);
    };
}
}
