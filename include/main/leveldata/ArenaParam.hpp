#pragma once
#include <globaldefs.h>
#include "main/data/ExcelBinaryData.hpp"

namespace dq6 {
namespace level {
    // dq6ds_arena_param.dat (record layout not known yet)
    struct ArenaParam {
        static const char* filename_;
        static ExcelBinaryData binary_;
        static void* addr_;
        static dss::File::LoadSwitch loadSwitch_;
        static char dataRegion[0x90];

        static void setup();
        static void cleanup();
    };
}
}
