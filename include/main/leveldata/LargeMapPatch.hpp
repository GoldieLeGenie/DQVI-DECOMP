#pragma once
#include <globaldefs.h>
#include "main/data/ExcelBinaryData.hpp"

namespace dq6 {
namespace level {
    // DQ VI (ov004, iOS dq6::level::LargeMapPatch): map pieces of the large map replaced by the story
    // (data/leveldata/dq6ds_largemap_patch.dat)
    struct LargeMapPatch {
        unsigned short flag;                        // 0x00 area flag that enables the patch
        unsigned char x;                            // 0x02 first block
        unsigned char y;                            // 0x03
        char name[0xf];                             // 0x04 file data/field/large/<name>.bin
        signed char flags13;                        // 0x13 bit 0: dark world, bits 1-3: width, bits 4-6: height

        int getWorld() { return (signed char)(flags13 & 1); }
        int getWidth() { return (signed char)((flags13 & 0xe) >> 1); }
        int getHeight() { return (signed char)((flags13 & 0x70) >> 4); }

        static LargeMapPatch* getRecord(int index) { return (LargeMapPatch*)binary_.getRecord(index, addr_, filename_, loadSwitch_); }
        static const char* filename_;
        static ExcelBinaryData binary_;
        static void* addr_;
        static dss::File::LoadSwitch loadSwitch_;
        static char dataRegion[0xa0];

        static void setup();
        static void cleanup();
    };
}
}
