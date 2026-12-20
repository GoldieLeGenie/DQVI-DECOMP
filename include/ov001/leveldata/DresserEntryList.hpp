#pragma once
#include <globaldefs.h>
#include "main/data/ExcelBinaryData.hpp"

namespace dq6 {
namespace level {
    // DQ VI: dq6ds_dresser_entry_list.dat (data in ov001)
    struct DresserEntryList {
        unsigned short cgNo;                        // 0x00
        unsigned char index;                       // 0x02
        signed char rank;                           // 0x03 bit n: entry of contest rank n + 1
        signed char message[2];                     // 0x04 bits 0-10: DresserGalleryMessage records 1-11, [1] bits 3-4: name type
        static const char* filename_;
        static ExcelBinaryData binary_;
        static void* addr_;
        static dss::File::LoadSwitch loadSwitch_;

        static void setup();
        static void cleanup();
        static DresserEntryList* getRecord(int index);         // inline
    };
}
}
