#pragma once
#include <globaldefs.h>
#include "main/data/ExcelBinaryData.hpp"

namespace dq6 {
namespace level {
    struct LoadMessage {
        static const char* filename_;
        static ExcelBinaryData binary_;
        static void* addr_;
        static dss::File::LoadSwitch loadSwitch_;
        static char dataRegion[144];
        static void setup();
        static int* getRecord(int index);       // record: message id
    };
}
}
