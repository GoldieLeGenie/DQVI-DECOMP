#pragma once
#include <globaldefs.h>
#include "main/data/ExcelBinaryData.hpp"

namespace dq6 {
namespace level {
    // DQ VI (iOS names): drum images of the 3 reel machines (types 10..), 16 or 32 images per machine
    struct SlotDrum3Reel {
        unsigned char name;                       // 0x00
        unsigned char drum1;                        // 0x01
        unsigned char drum2;                        // 0x02
        unsigned char drum3;                        // 0x03

        static const char* filename_;
        static ExcelBinaryData binary_;
        static void* addr_;
        static dss::File::LoadSwitch loadSwitch_;
        static char dataRegion[0x180];

        static void setup();
        static void cleanup();
        static SlotDrum3Reel* getRecord(int index);
    };

    // drum images of the 5 reel machines (types 0-9), 16 images per machine
    struct SlotDrum5Reel {
        unsigned char drum5;                        // 0x00
        unsigned char name;                         // 0x01
        unsigned char drum1;                        // 0x02
        unsigned char drum2;                        // 0x03
        unsigned char drum3;                        // 0x04
        unsigned char drum4;                        // 0x05
        unsigned char dummy0;                       // 0x06
        unsigned char dummy1;                       // 0x07

        static const char* filename_;
        static ExcelBinaryData binary_;
        static void* addr_;
        static dss::File::LoadSwitch loadSwitch_;
        static char dataRegion[0x280];

        static void setup();
        static void cleanup();
        static SlotDrum5Reel* getRecord(int index);
    };
}
}
