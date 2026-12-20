#pragma once
#include <globaldefs.h>
#include "main/data/ExcelBinaryData.hpp"

namespace dq6 {
namespace level {
    // prizes of the medal king
    struct MedalPrize {
        unsigned short item;                    // 0x00
        unsigned char medal;                    // 0x02 medals needed

        static const char* filename_;
        static ExcelBinaryData binary_;
        static void* addr_;
        static dss::File::LoadSwitch loadSwitch_;
        static char dataRegion[44];
        static void setup();
        static void cleanup();
        static MedalPrize* getRecord(int index);
    };
}
}
