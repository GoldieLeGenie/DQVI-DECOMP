#pragma once
#include <globaldefs.h>
#include "main/data/ExcelBinaryData.hpp"

namespace dq6 {
namespace level {
    // DQ VI: dq6ds_dresser_bonus_equipment.dat (data in ov001)
    struct DresserBonusEquipment {
        unsigned char index;                       // 0x00
        unsigned char equip[5];                     // 0x01 items of the set (0: none)
        unsigned char point;                        // 0x06 bonus points
        signed char equipCount;                     // 0x07 bits 0-2: items in the set
        static const char* filename_;
        static ExcelBinaryData binary_;
        static void* addr_;
        static dss::File::LoadSwitch loadSwitch_;

        static void setup();
        static void cleanup();
        static DresserBonusEquipment* getRecord(int index);         // inline
    };
}
}
