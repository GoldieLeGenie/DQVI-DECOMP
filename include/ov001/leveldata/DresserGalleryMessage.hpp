#pragma once
#include <globaldefs.h>
#include "main/data/ExcelBinaryData.hpp"

namespace dq6 {
namespace level {
    // DQ VI: dq6ds_dresser_gallery_message.dat (data in ov001)
    struct DresserGalleryMessage {
        int messageNo;                              // 0x00
        static const char* filename_;
        static ExcelBinaryData binary_;
        static void* addr_;
        static dss::File::LoadSwitch loadSwitch_;

        static void setup();
        static void cleanup();
        static DresserGalleryMessage* getRecord(int index);         // inline
    };
}
}
