#pragma once
#include <globaldefs.h>
#include "main/data/ExcelBinaryData.hpp"

namespace dq6 {
namespace level {
    // DQ VI: dq6ds_dream_result_list.dat (record layout not known yet)
    struct DreamResultList {
        unsigned short mapNameId;                   // 0x00 map of the dream place
        unsigned short condition;                   // 0x02 0: the place is open from the start

        static const char* filename_;
        static ExcelBinaryData binary_;
        static void* addr_;
        static dss::File::LoadSwitch loadSwitch_;

        static void setup();
        static void cleanup();
        static DreamResultList* getRecord(int index);
    };
}
}
