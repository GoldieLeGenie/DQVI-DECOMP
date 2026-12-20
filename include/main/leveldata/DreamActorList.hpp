#pragma once
#include <globaldefs.h>
#include "main/data/ExcelBinaryData.hpp"

namespace dq6 {
namespace level {
    // DQ VI: dq6ds_dream_actor_list.dat (record layout not known yet)
    struct DreamActorList {
        unsigned char speakingMessage[8];            // 0x00
        unsigned short posing;                      // 0x08 posing of the dream actor (TownCharacterManager::setPosing)
        unsigned short openType;                    // 0x0A 0: open, 1: when the player of playerIndex is there
        unsigned char actorId;               // 0x0C
        unsigned char openDreamCount;               // 0x0D 1-4: checked after 0/5/10/15 dreams (0: never)
        unsigned char playerIndex;                  // 0x0E

        static const char* filename_;
        static ExcelBinaryData binary_;
        static void* addr_;
        static dss::File::LoadSwitch loadSwitch_;

        static void setup();
        static void cleanup();
        static DreamActorList* getRecord(int index);
    };
}
}
