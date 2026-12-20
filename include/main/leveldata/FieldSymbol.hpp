#pragma once
#include <globaldefs.h>
#include "main/data/ExcelBinaryData.hpp"

namespace dq6 {
namespace level {
    struct FieldSymbol {
        unsigned long message;                      // 0x00
        unsigned short uid;                         // 0x04
        unsigned short item;                        // 0x06
        unsigned short posY;                        // 0x08
        unsigned short posX;                        // 0x0A
        unsigned short unknown0C;                   // 0x0C
        char byte_1;                                // 0x0E world (bits 0-2), symbol (bits 3-6)
        char byte_2;                                // 0x0F walk type (bits 4-7): 0 on foot, else only with the vehicle 2

        static const char* filename_;
        static ExcelBinaryData binary_;
        static void* addr_;
        static dss::File::LoadSwitch loadSwitch_;
        static char dataRegion[4592];

        unsigned short getUid();
        unsigned short getPosY();
        unsigned short getPosX();
        char getWorld();
        int getSymbol();
        char getWalkType();
        static unsigned int getArraySize();
        static void setup();
        static void cleanup();
        static FieldSymbol* getRecord(int index);
    };
}
}
