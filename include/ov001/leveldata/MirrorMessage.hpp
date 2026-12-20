#pragma once
#include <globaldefs.h>
#include "main/data/ExcelBinaryData.hpp"

namespace dq6 {
namespace level {
    struct MirrorMessage {
        unsigned long message;              // 0x00
        unsigned short flag;                // 0x04 area flag (DQ VI)
        unsigned char leader;               // 0x06 0: any, else the party leader's kind (8: 8 and more)
        char byte_1;                        // 0x07
        char byte_2;                        // 0x08
        unsigned char dummy0[3];            // 0x09

        static const char* filename_;
        static ExcelBinaryData binary_;
        static void* addr_;
        static dss::File::LoadSwitch loadSwitch_;
        static char dataRegion[0x264];

        static void setup();
        static void cleanup();
        static MirrorMessage* getRecord(int index);
        static unsigned int getArraySize();

        char getFlagSet();                  // DQ VI: the message needs the flag set (else: not set)
        char getCount();
        char getVoice1();
        char getVoice2();
        char getVoice3();
    };
}
}
