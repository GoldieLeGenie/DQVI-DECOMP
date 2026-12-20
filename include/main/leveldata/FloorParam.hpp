#pragma once
#include <globaldefs.h>
#include "main/data/ExcelBinaryData.hpp"

namespace dq6 {
namespace level {
    struct FloorParam {
        unsigned char bgm;                          // 0x00
        char battlefloor;                           // 0x01
        char eventfloor;                            // 0x02
        char byte_1;                                // 0x03 0x01, 0x02, 0x0C: StageAttribute flags; 0xF0 map icon
        char byte_2;                                // 0x04 0x0F shop icon; 0xF0 rula
        char byte_3;                                // 0x05 0x0F riremito; 0xF0 carriage picture
        char byte_4;                                // 0x06 0x0F no carriage; 0xF0 no picture
        char byte_5;                                // 0x07 0x0F save; 0xF0 encount

        static const char* filename_;
        static ExcelBinaryData binary_;
        static void* addr_;
        static dss::File::LoadSwitch loadSwitch_;
        static char dataRegion[8];

        char getBattlefloor();
        char getEventfloor();
        char getOogoe();
        char getKeepModelTexture();
        char getHiddenCharaAlt();
        char getIcon_map();
        char getIcon_shop();
        char getIcon_rotate();
        char getRula();
        char getRiremito();
        char getLanaruta();
        char getHorsepict();
        char getNohorse();
        char getNopict();
        char getSave();
        char getYami();
        char getEncount();
        static void setup();
        static void cleanup();
        static FloorParam* getRecord(int index);
    };
}
}
