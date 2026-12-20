#pragma once
#include <globaldefs.h>
#include "main/data/ExcelBinaryData.hpp"

namespace dq6 {
namespace level {
    // Table loader. The record fields have not been reconstructed yet.
    struct PlayAction {
        static const char* filename_;
        static ExcelBinaryData binary_;
        static void* addr_;
        static dss::File::LoadSwitch loadSwitch_;
        static char dataRegion[340];

        static void setup();
        static PlayAction* getRecord(int index);
    };
}
}
