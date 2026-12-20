#pragma once
#include <globaldefs.h>
#include "main/data/ExcelBinaryData.hpp"

namespace dq6 {
namespace level {
    struct SplitMessage {
        // DQ VI layout: one message per test of ActionMessageSplit (named after the getMessage* that reads it)
        unsigned long branch;                             // 0x00
        unsigned long playerMany;                         // 0x04
        unsigned long monster1GSingular;                  // 0x08
        unsigned long monster1GPlural;                    // 0x0C
        unsigned long monsterD;                           // 0x10
        unsigned long targetPosonOrVenom;                 // 0x14
        unsigned long targetNoManusa;                     // 0x18
        unsigned long targetManusa;                       // 0x1C
        unsigned long targetMpNoZero;                     // 0x20
        unsigned long targetMpZero;                       // 0x24
        unsigned long targetAlive;                        // 0x28
        unsigned long targetDead;                         // 0x2C
        unsigned long unused30;                     // 0x30
        unsigned long actorMale;                          // 0x34
        unsigned long noSpace;                            // 0x38
        unsigned long noUse;                              // 0x3C
        unsigned long ruraOff;                            // 0x40
        unsigned long riremitoOff;                        // 0x44
        unsigned long itemInBox;                          // 0x48
        unsigned long monsterInBox;                       // 0x4C
        unsigned long goldInBox;                          // 0x50
        unsigned long zeroInBox;                          // 0x54
        unsigned long itemInPot;                          // 0x58
        unsigned long monsterInPot;                       // 0x5C
        unsigned long goldInPot;                          // 0x60
        unsigned long zeroInPot;                          // 0x64
        unsigned long noTarget;                           // 0x68
        unsigned long special;                            // 0x6C
        unsigned long playerOne;                          // 0x70
        unsigned long targetNoPosonOrVenom;               // 0x74
        unsigned long actorNotMale;                       // 0x78
        unsigned long targetSleep;                        // 0x7C
        unsigned long targetSpazz;                        // 0x80
        unsigned long targetOnceBreak;                    // 0x84
        unsigned long targetNoSleepSlazzOnceBreak;        // 0x88
        unsigned long targetDieImmediately;               // 0x8C
        unsigned long targetPcNearDeathDamage;            // 0x90
        unsigned long targetMonsterNearDeathDamage;       // 0x94
        unsigned long targetNoMosyasu;                    // 0x98
        unsigned long targetMosyasu;                      // 0x9C
        unsigned long actorBarballa;                      // 0xA0
        unsigned long actorNotBarballa;                   // 0xA4
        unsigned long winRightHand;                       // 0xA8
        unsigned long winLeftHand;                        // 0xAC
        unsigned long drawHand;                           // 0xB0
        unsigned long heads;                              // 0xB4
        unsigned long reverse;                            // 0xB8
        unsigned long successUkenagashi;                  // 0xBC
        unsigned long failedUkenagashi;                   // 0xC0
        unsigned long successManemane;                    // 0xC4
        unsigned long failedManemane;                     // 0xC8
        unsigned long useBag;                             // 0xCC
        unsigned long useNoBag;                           // 0xD0
        unsigned long ableToFry;                          // 0xD4
        unsigned long notCarriageEnable;                  // 0xD8
        unsigned long useInBuilding;                      // 0xDC
        unsigned long useHazamaField;                     // 0xE0
        unsigned long northEast;                          // 0xE4
        unsigned long southEast;                          // 0xE8
        unsigned long northWest;                          // 0xEC
        unsigned long southWest;                          // 0xF0
        unsigned long findItem;                           // 0xF4
        unsigned long findGold;                           // 0xF8
        unsigned long notFind;                            // 0xFC
        unsigned long targetOne;                          // 0x100
        unsigned long targetMany;                         // 0x104
        unsigned long targetSleepSlazzPath;               // 0x108
        unsigned long disableGround;                      // 0x10C
        unsigned long enableGroundFailed;                 // 0x110
        unsigned long noUseS07d;                          // 0x114
        unsigned long useS07d;                            // 0x118
        unsigned long rideOn;                             // 0x11C
        unsigned long useNoInField;                       // 0x120
        unsigned long useInFieldWithoutEncount;           // 0x124
        unsigned long noEnergyOn;                         // 0x128
        unsigned long noEnergyOff;                        // 0x12C
        unsigned long spiritSong;                         // 0x130
        unsigned long noSpiritSong;                       // 0x134
        unsigned long useInField;                         // 0x138

        static const char* filename_;
        static ExcelBinaryData binary_;
        static void* addr_;
        static dss::File::LoadSwitch loadSwitch_;
        static char dataRegion[3160];

        static void setup();
        static void cleanup();
        static SplitMessage* getRecord(int index);
        static unsigned int getArraySize();
    };
}
}
