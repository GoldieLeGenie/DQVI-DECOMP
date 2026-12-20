#pragma once
#include <globaldefs.h>
#include "main/data/ExcelBinaryData.hpp"

namespace dq6 {
namespace level {
    struct EventList {
        // DQ VI layout (from Status::setEventParty)
        unsigned long gold;                         // 0x00
        unsigned short index;                       // 0x04 0: the next party member of the record above
        unsigned short weapon;                      // 0x06
        unsigned short armor;                       // 0x08
        unsigned short shield;                      // 0x0A
        unsigned short helmet;                      // 0x0C
        unsigned short accessory;                   // 0x0E
        unsigned short mapNameId;              // 0x10
        unsigned char level;                        // 0x12
        unsigned char characterIndex;               // 0x13
        unsigned char eventJob;                     // 0x14 record of dq6ds_event_job.dat
        unsigned char job;                          // 0x15 the job the character has
        char caption[128];                          // 0x16
        char floor[12];                             // 0x96
        char byte_A2;                               // 0xA2 0x0F chapter, 0xF0 character
        unsigned char dummy0;                       // 0xA3

        static const char* filename_;
        static ExcelBinaryData binary_;
        static void* addr_;
        static dss::File::LoadSwitch loadSwitch_;

        static void setup();
        static void cleanup();
        static EventList* getRecord(int index);
        static unsigned int getArraySize();
        unsigned short getIndex();
        unsigned short getGold();
        unsigned short getWeapon();
        unsigned short getArmor();
        unsigned short getShield();
        unsigned short getHelmet();
        unsigned short getAccessory();
        unsigned char getLevel();
        char getCharacter();
        char* getFloor();
        char getChapter();
    };
}
}
