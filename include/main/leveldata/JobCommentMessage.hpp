#pragma once
#include <globaldefs.h>
#include "main/data/ExcelBinaryData.hpp"

namespace dq6 {
namespace level {
    // Table loader; record fields are not reconstructed here.
    struct JobCommentMessage {
        static const char* filename_;
        static ExcelBinaryData binary_;
        static void* addr_;
        static dss::File::LoadSwitch loadSwitch_;
        static char dataRegion[64];
        static void setup();
        static void cleanup();
    };
}
}
