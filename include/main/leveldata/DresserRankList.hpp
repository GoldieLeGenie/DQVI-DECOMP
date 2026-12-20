#pragma once
#include <globaldefs.h>
#include "main/data/ExcelBinaryData.hpp"

namespace dq6 {
namespace level {
    // DQ VI: dq6ds_dresser_rank_list.dat, prizes of the best dresser contest ranks (data in ov001)
    struct DresserRankList {
        unsigned short minPoint;                    // 0x00 points of the winning NPC: minPoint + rand(maxPoint - minPoint)
        unsigned short maxPoint;                    // 0x02
        unsigned char item;                         // 0x04 prize of the rank
        signed char limitation;                     // 0x05 bits 0-1: 0 anyone, 1 men only, 2 women only, 3 monsters only

        static const char* filename_;
        static ExcelBinaryData binary_;
        static void* addr_;
        static dss::File::LoadSwitch loadSwitch_;

        static void setup();
        static void cleanup();
        static DresserRankList* getRecord(int index);
    };
}
}
