#pragma once
#include <globaldefs.h>
#include "main/data/ExcelBinaryData.hpp"

namespace dq6 {
namespace level {
    // dq6ds_endroll_separate.dat: line count of each part of the staff roll
    struct EndrollSeparate {
        unsigned char lineCount_;               // 0x00

        static const char* filename_;
        static ExcelBinaryData binary_;
        static void* addr_;
        static dss::File::LoadSwitch loadSwitch_;
        static char dataRegion[0x14];

        static void setup();
        static void cleanup();
        static EndrollSeparate* getRecord(int index);
    };
}
}
