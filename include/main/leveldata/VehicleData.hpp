#pragma once
#include <globaldefs.h>
#include "main/data/ExcelBinaryData.hpp"

namespace dq6 {
namespace level {
    struct VehicleData {
        int shipX;                                  // 0x00
        int shipY;                                  // 0x04
        int carpetX;                                // 0x08 DQ VI: second position (VehicleStatus::setRuraLocation)
        int carpetY;                                // 0x0C
        unsigned short placeNum;                    // 0x10
        unsigned short unknown12_;                  // 0x12
        unsigned char id;                           // 0x14
        char byte_1;                                // 0x15
        char byte_16;                               // 0x16 7: second area, 0x78: type (0: two positions, 1: ship)
        unsigned char dummy1;                       // 0x17

        static const char* filename_;
        static ExcelBinaryData binary_;
        static void* addr_;
        static dss::File::LoadSwitch loadSwitch_;
        static char dataRegion[1320];

        int getShipX();
        int getShipY();
        unsigned char getId();
        unsigned short getPlaceNum();
        unsigned short getFloor();
        char getYounenki();
        char getSeinenki();
        char getSounenki();
        static void setup();
        static void cleanup();
        static VehicleData* getRecord(int index);
        static unsigned int getArraySize();
    };
}
}
