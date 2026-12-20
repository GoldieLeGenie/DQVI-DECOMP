#pragma once
#include <globaldefs.h>
#include "main/data/ExcelBinaryData.hpp"

namespace dq6 {
namespace level {
    struct EventFlag {
        // DQ VI layout (from Status::setEventFlag)
        unsigned short flag[16];                    // 0x00 set by every event up to this one
        unsigned short waitFlag[6];                 // 0x20 set by this event only
        unsigned short eventIndex;              // 0x2C
        unsigned short flag17;                      // 0x2E
        unsigned char NPC;                          // 0x30
        unsigned char church;                       // 0x31 record of map_church.dat
        char byte_32;                               // 0x32 town flags 1-7 (bits 1-7)
        char byte_33;                               // 0x33 town flags 8-15
        char byte_34;                               // 0x34 town flags 16-24 (bit 0: flag 20)
        char byte_35;                               // 0x35 town flags 25-32
        char byte_36;                               // 0x36 town flags 33-38
        unsigned char dummy0;                       // 0x37

        static const char* filename_;
        static ExcelBinaryData binary_;
        static void* addr_;
        static dss::File::LoadSwitch loadSwitch_;

        static void setup();
        static void cleanup();
        static EventFlag* getRecord(int index);
        unsigned short getFlag1();
        unsigned short getFlag2();
        unsigned short getFlag3();
        unsigned short getFlag4();
        unsigned short getFlag5();
        unsigned short getFlag6();
        unsigned short getFlag7();
        unsigned short getFlag8();
        unsigned short getFlag9();
        unsigned short getFlag10();
        unsigned short getFlag11();
        unsigned short getFlag12();
        unsigned short getWaitFlag1();
        unsigned short getWaitFlag2();
        unsigned short getWaitFlag3();
        unsigned short getWaitFlag4();
        unsigned short getWaitFlag5();
        unsigned short getWaitFlag6();
        unsigned char getNPC();
        char getTownFlag1();
        char getTownFlag2();
        char getTownFlag3();
        char getTownFlag4();
        char getTownFlag5();
        char getTownFlag6();
        char getTownFlag7();
        char getTownFlag8();
        char getTownFlag9();
        char getTownFlag10();
        char getTownFlag11();
        char getTownFlag12();
        char getTownFlag13();
        char getTownFlag14();
        char getTownFlag15();
        char getTownFlag16();
        char getTownFlag17();
        char getTownFlag18();
        char getTownFlag19();
        char getTownFlag20();
    };
}
}
