#pragma once
#include <globaldefs.h>
#include "main/data/ExcelBinaryData.hpp"

namespace dq6 {
namespace level {
    // dq6ds_event_job.dat: the job levels a character starts an event with
    struct EventJob {
        unsigned char id;               // 0x00
        char level[9];                              // 0x01 two jobs per byte (low nibble first), level 0: not learnt

        static const char* filename_;
        static ExcelBinaryData binary_;
        static void* addr_;
        static dss::File::LoadSwitch loadSwitch_;

        static void setup();
        static void cleanup();
        static EventJob* getRecord(int index);
    };
}
}
