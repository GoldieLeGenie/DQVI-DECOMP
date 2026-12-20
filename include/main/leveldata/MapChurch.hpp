#pragma once
#include <globaldefs.h>
#include "main/data/ExcelBinaryData.hpp"
#include "nitro/fx.hpp"

namespace dq6 {
namespace level {
    struct MapChurch {
        fx32 playerX;                               // 0x00
        fx32 playerY;                               // 0x04
        fx32 playerZ;                               // 0x08
        unsigned short direction;                   // 0x0C
        unsigned short settingflag;                 // 0x0E
        unsigned short checkflag;                   // 0x10
        unsigned short floor;                       // 0x12
        unsigned short conditionflag;               // 0x14 DQ VI: area flag choosing the church (0: none)
        unsigned char ruraLocation[4];                    // 0x16
        unsigned char placeName;                    // 0x1A DQ VI: place shown in the adventure log list
        char byte_1;                                // 0x1B 0x02: load only, 0x04: value of conditionflag

        static const char* filename_;
        static ExcelBinaryData binary_;
        static void* addr_;
        static dss::File::LoadSwitch loadSwitch_;

        fx32 getPlayerX();
        fx32 getPlayerY();
        fx32 getPlayerZ();
        unsigned short getDirection();
        unsigned short getSettingflag();
        unsigned short getCheckflag();
        unsigned short getFloor();
        char getChurchman();
        unsigned short getRanafloor();
        unsigned char getLocationSounen();
        unsigned char getLocationSeinen();
        char getLoadOnly();
        char getConditionValue();
        char getMapTime();
        char getChapter();
        static void setup();
        static void cleanup();
        static MapChurch* getRecord(int index);
        static unsigned int getArraySize();
    };
}
}
