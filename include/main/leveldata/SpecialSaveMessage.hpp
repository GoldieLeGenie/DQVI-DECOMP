#pragma once
#include <globaldefs.h>
#include "main/data/ExcelBinaryData.hpp"

namespace dq6 {
namespace level {
    // DQ VI: dq6ds_special_save_message.dat (record layout not known yet)
    struct SpecialSaveMessage {
        static const char* filename_;
        static ExcelBinaryData binary_;
        static void* addr_;
        static dss::File::LoadSwitch loadSwitch_;
        static char dataRegion[0xc8];

        static void setup();
        static void cleanup();
    };
}
}
