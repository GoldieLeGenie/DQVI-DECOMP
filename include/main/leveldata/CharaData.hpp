#pragma once
#include <globaldefs.h>
#include "main/data/ExcelBinaryData.hpp"

namespace dq6 {
namespace level {
    struct CharaData {
        unsigned short index;                       // 0x00
        unsigned char height;                       // 0x02
        unsigned char width;                        // 0x03
        char byte_1;                                // 0x04
        unsigned char dummy0;                       // 0x05
        char voiceFlag;                             // 0x06 DQ VI: the voice in bits 1-2
        unsigned char dummy2;                       // 0x07

        static const char* filename_;
        static ExcelBinaryData binary_;
        static void* addr_;
        static dss::File::LoadSwitch loadSwitch_;
        static char dataRegion[3104];

        unsigned short getIndex();
        unsigned char getHeight();
        unsigned char getWidth();
        void setWidth(unsigned char width);
        int getVoice();                             // DQ VI: (voiceFlag & 6) >> 1
        char getType();
        char getAnim();
        void setType(char type);
        static void setup();
        static void cleanup();
        static CharaData* getRecord(int index);
        static unsigned int getArraySize();
    };
}
}
