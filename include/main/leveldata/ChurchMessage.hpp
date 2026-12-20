#pragma once
#include <globaldefs.h>
#include "main/data/ExcelBinaryData.hpp"

namespace dq6 {
namespace level {
    // Table loader; record fields are not reconstructed here.
    struct ChurchMessage {
        unsigned long message1;                     // 0x00 DQ VI (town church commands)
        unsigned long message2;                     // 0x04
        char byte_1;                                // 0x08 0x01: vocal sound

        static const char* filename_;
        static ExcelBinaryData binary_;
        static void* addr_;
        static dss::File::LoadSwitch loadSwitch_;
        static char dataRegion[528];
        static void setup();
        static void cleanup();
        static ChurchMessage* getRecord(int index);
        char getVocalSound();
    };
}
}
