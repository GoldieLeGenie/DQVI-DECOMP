#pragma once
#include <globaldefs.h>
#include "main/data/ExcelBinaryData.hpp"

namespace dq6 {
    namespace level {
        // the vocation table (data/leveldata/dq6ds_player_job.dat), one record
        // per DQ6_PLAYER_JOB: the rates (percent) applied to the base stats,
        // and the bonuses a mastered job (level 8) adds
        struct PlayerJob {
            unsigned short expLevel8;               // 0x00
            unsigned char jobIndex;           // 0x02
            unsigned char hpMaxRate;                // 0x03
            unsigned char mpMaxRate;                // 0x04
            unsigned char strengthRate;             // 0x05
            unsigned char agilityRate;              // 0x06
            unsigned char protectionRate;           // 0x07
            unsigned char wisdomRate;               // 0x08
            unsigned char coolRate;                 // 0x09
            unsigned char hpMaxBonus;               // 0x0A
            unsigned char mpMaxBonus;               // 0x0B
            unsigned char strengthBonus;            // 0x0C
            unsigned char agilityBonus;             // 0x0D
            unsigned char battleAction1Level1;      // 0x0E
            unsigned char battleAction2Level1;      // 0x0F
            unsigned char fieldActionLevel1;        // 0x10
            unsigned char expLevel2;                // 0x11
            unsigned char titleLevel1;              // 0x12 job level titles (message offsets)
            unsigned char titleLevel2;              // 0x13
            unsigned char battleAction1Level2;      // 0x14
            unsigned char battleAction2Level2;      // 0x15
            unsigned char fieldActionLevel2;        // 0x16
            unsigned char expLevel3;                // 0x17
            unsigned char titleLevel3;              // 0x18
            unsigned char battleAction1Level3;      // 0x19
            unsigned char battleAction2Level3;      // 0x1A
            unsigned char fieldActionLevel3;        // 0x1B
            unsigned char expLevel4;                // 0x1C
            unsigned char titleLevel4;              // 0x1D
            unsigned char battleAction1Level4;      // 0x1E
            unsigned char battleAction2Level4;      // 0x1F
            unsigned char fieldActionLevel4;        // 0x20
            unsigned char expLevel5;                // 0x21
            unsigned char titleLevel5;              // 0x22
            unsigned char battleAction1Level5;      // 0x23
            unsigned char battleAction2Level5;      // 0x24
            unsigned char fieldActionLevel5;        // 0x25
            unsigned char expLevel6;                // 0x26
            unsigned char titleLevel6;              // 0x27
            unsigned char battleAction1Level6;      // 0x28
            unsigned char battleAction2Level6;      // 0x29
            unsigned char fieldActionLevel6;        // 0x2A
            unsigned char expLevel7;                // 0x2B
            unsigned char titleLevel7;              // 0x2C
            unsigned char battleAction1Level7;      // 0x2D
            unsigned char battleAction2Level7;      // 0x2E
            unsigned char fieldActionLevel7;        // 0x2F
            unsigned char titleLevel8;              // 0x30
            unsigned char battleAction1Level8;      // 0x31
            unsigned char battleAction2Level8;      // 0x32
            unsigned char fieldActionLevel8;        // 0x33
            char byte_34;                           // 0x34 bit 0: protection bonus, bit 1: wisdom bonus
            char byte_35;                           // 0x35 bits 3-6: cool bonus
            unsigned char unused36[2];        // 0x36

            static const char* filename_;
            static ExcelBinaryData binary_;
            static void* addr_;
            static dss::File::LoadSwitch loadSwitch_;
            static char dataRegion[0x428];

            static void setup();
            static void cleanup();
            static PlayerJob* getRecord(int index);
            char getProtectionBonus();
            char getWisdomBonus();
            char getCoolBonus();
        };
    }
}
