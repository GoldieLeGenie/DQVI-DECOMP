#pragma once
#include <globaldefs.h>
#include "main/data/ExcelBinaryData.hpp"

namespace dq6 {
    namespace level {
        // level table of one party member (data/leveldata/dq6ds_player_level14.dat):
        // the record of level N is the stats at that level
        struct PlayerData14 {
            unsigned long exp;                      // 0x00
            unsigned short strength;                // 0x04
            unsigned short agility;                 // 0x06
            unsigned short vitality;                // 0x08 protection
            unsigned short intelligence;            // 0x0A wisdom
            unsigned short HP;                      // 0x0C
            unsigned short MP;                      // 0x0E
            unsigned short actions[10];             // 0x10 actions learned at this level (not split yet)
            unsigned char level;                    // 0x24
            unsigned char cool;                     // 0x25
            unsigned char dummy0[2];                // 0x26

            static const char* filename_;
            static ExcelBinaryData binary_;
            static void* addr_;
            static dss::File::LoadSwitch loadSwitch_;

            static char dataRegion[40];
            static void setup();
            static void cleanup();
            static PlayerData14* getRecord(int index)
            {
                return (PlayerData14*)binary_.getRecord(index, addr_, filename_, loadSwitch_);
            }
        };
    }
}
