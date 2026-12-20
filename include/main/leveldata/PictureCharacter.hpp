#pragma once
#include <globaldefs.h>
#include "main/data/ExcelBinaryData.hpp"

namespace dq6 {
namespace level {
    struct PictureCharacter {
        unsigned short area[4];                     // 0x00 areas where the picture character is shown
        char unk08;                                 // 0x08
        unsigned char chara;                        // 0x09
        char fieldTypes;                            // 0x0A one bit per field type

        static const char* filename_;
        static ExcelBinaryData binary_;
        static void* addr_;
        static dss::File::LoadSwitch loadSwitch_;
        static char dataRegion[132];
        static void setup();
    };
}
}
