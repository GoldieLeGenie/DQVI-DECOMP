#pragma once
#include <globaldefs.h>
#include "main/data/ExcelBinaryData.hpp"

namespace dq6 {
namespace level {
    // DQ VI: the curling level data (data in ov002; record layouts not known yet)
    struct CurlingCource {
        int windMin;                                // 0x00
        int windMax;                                // 0x04
        int stopCameraPosZ;                         // 0x08
        int stopCameraDistance;                     // 0x0C
        unsigned short mapNameId;                   // 0x10 map of the course
        unsigned short stoneChrId;                      // 0x12
        unsigned short paramUid[12];                // 0x14 first map uid of each entity group
        unsigned short needScore;                   // 0x2C
        short targetZ;                              // 0x2E
        unsigned char stopCameraFrame;              // 0x30
        unsigned char unused31[0x2];                  // 0x31
        unsigned char paramData[0x24];              // 0x33 index/count of the groups (irregular order)
        unsigned char needBustCount;                // 0x57
        signed char targetX;                        // 0x58
        signed char cameraStartZ;                   // 0x59 z where the course preview camera starts (also the goal of the jump courses)
        signed char flags5A;                        // 0x5A bit 1: camera end move, bits 2-7: group types 0-2
        signed char flags5B;                        // 0x5B group types 3-6
        signed char flags5C;                        // 0x5C group types 7-10
        signed char flags5D;                        // 0x5D bits 0-1: group type 11, bits 5-7: course type

        static CurlingCource* getRecord(int index);
        static const char* filename_;
        static ExcelBinaryData binary_;
        static void* addr_;
        static dss::File::LoadSwitch loadSwitch_;
        static char dataRegion[0x2a0];
        static void setup();
        static void cleanup();
    };
    struct CurlingMonster {
        int power;                                  // 0x00 attack needed to beat it
        int momentum;                               // 0x04 removed from the stone
        int speed;                                  // 0x08 moving monsters
        int radius;                                 // 0x0C
        unsigned short se;                          // 0x10
        unsigned short effect;                      // 0x12
        unsigned short chrId;                       // 0x14 0: invisible barrier
        unsigned short score;                       // 0x16
        unsigned short se2;                         // 0x18 when it is not beaten
        unsigned short effect2;                     // 0x1A
        signed char flags1C;                        // 0x1C
        signed char flags1D;                        // 0x1D bits 0-3: stop count, bits 4-7: kind
        signed char flags1E;                        // 0x1E bits 4-7

        int getKind() { return (signed char)((flags1D & 0xf0) >> 4); }

        static CurlingMonster* getRecord(int index);
        static const char* filename_;
        static ExcelBinaryData binary_;
        static void* addr_;
        static dss::File::LoadSwitch loadSwitch_;
        static char dataRegion[0x160];
        static void setup();
        static void cleanup();
    };
    struct CurlingItem {
        int momentum;                               // 0x00 added to the stone
        unsigned short se;                          // 0x04
        unsigned short effect;                      // 0x06
        unsigned char score;                        // 0x08
        unsigned char unused09;                       // 0x09
        signed char flags0A;                        // 0x0A bits 0-2: magic type, bits 3-5: magic type 2
        signed char flags0B;                        // 0x0B bits 0-2: needed magic level, bits 3-5: magic level added

        int getMagicType() { return (signed char)(flags0A & 7); }
        int getMagicType2() { return (signed char)((flags0A & 0x38) >> 3); }
        int getNeedLevel() { return (signed char)(flags0B & 7); }
        int getAddLevel() { return (signed char)((flags0B & 0x38) >> 3); }

        static CurlingItem* getRecord(int index);
        static const char* filename_;
        static ExcelBinaryData binary_;
        static void* addr_;
        static dss::File::LoadSwitch loadSwitch_;
        static char dataRegion[0xd0];
        static void setup();
        static void cleanup();
    };
    struct CurlingRockLocation {
        unsigned short uid;                         // 0x00 moving rock
        unsigned short right;                       // 0x02 map uid of the right end
        unsigned short left;                        // 0x04 map uid of the left end

        static CurlingRockLocation* getRecord(int index);
        static const char* filename_;
        static ExcelBinaryData binary_;
        static void* addr_;
        static dss::File::LoadSwitch loadSwitch_;
        static char dataRegion[0x68];
        static void setup();
        static void cleanup();
    };
    struct CurlingPinMotion {
        int power;                                  // 0x00
        unsigned short effect;                      // 0x04
        unsigned short se;                          // 0x06
        unsigned char score;                        // 0x08
        signed char flags09;                        // 0x09
        signed char flags0A;                        // 0x0A bits 0-3: animation, bits 4-7
        signed char flags0B;                        // 0x0B bits 0-3: last animation

        static CurlingPinMotion* getRecord(int index);
        static const char* filename_;
        static ExcelBinaryData binary_;
        static void* addr_;
        static dss::File::LoadSwitch loadSwitch_;
        static char dataRegion[0x54];
        static void setup();
        static void cleanup();
    };
}
}
