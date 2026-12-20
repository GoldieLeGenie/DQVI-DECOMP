#pragma once
#include <globaldefs.h>
#include "main/data/ExcelBinaryData.hpp"

namespace dq6 {
namespace level {
    // DQ VI: dq6ds_curling_cource_menu.dat, the stages of the slime curling (data in ov001)
    struct CurlingCourceMenu {
        unsigned char messages[0xA];                  // 0x00
        unsigned short nameId;                      // 0x0A stage name (message 0xf51e0 + nameId)
        unsigned short needScore;                   // 0x0C best score of needStage that opens this stage
        unsigned char nextStageScore[2];                    // 0x0E
        unsigned char needPlayCount;                // 0x10 play count that opens this stage (0: none)
        unsigned char areaFlag;                     // 0x11 area flag needed to open this stage (0: none)
        signed char flags;                          // 0x12 bits 3-5: stage + 1 whose best score opens this stage (0: none)

        int getNeedStage() { return (signed char)((flags & 0x38) >> 3); }

        static const char* filename_;
        static ExcelBinaryData binary_;
        static void* addr_;
        static dss::File::LoadSwitch loadSwitch_;
        static char dataRegion[0x8c];

        static void setup();
        static void cleanup();
        static CurlingCourceMenu* getRecord(int index);
    };
}
}
