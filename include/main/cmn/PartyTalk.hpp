#pragma once
#include <globaldefs.h>
#include "main/cmn/PartyTalkData.hpp"

namespace cmn {
    // DQ VI: a record of dq6ds_partytalk_chapterN.dat (all the chapters share the layout)
    struct PARTY_TALK_RECORD {
        unsigned long priorityValue;            // 0x00 value of the priority check
        unsigned long value1;                   // 0x04 value of condition 1
        unsigned long value2;                   // 0x08 value of condition 2
        unsigned long conductValue;             // 0x0C value of the conduct (flag set by setPartyTalkFlag)
        unsigned long message;                  // 0x10
        unsigned short flagOn;                  // 0x14 an area flag that must be set
        unsigned short flagOff;                 // 0x16 an area flag that must not be set
        unsigned short floor;                  // 0x18
        unsigned short format;                  // 0x1A message counts (decimal digits)
        unsigned char voice;                    // 0x1C player of the voice pattern
        char alivePC;                           // 0x1D a player that must be in the party
        char byte_1E;                           // 0x1E delete (bit 0), sound slot (bits 1-3), priority (bits 4-7)
        char byte_1F;                           // 0x1F condition 1 (bits 0-3), condition 2 (bits 4-7)
        char byte_20;                           // 0x20 conduct (bits 0-3), voice pattern (bits 4-7)

        char getDelete() { return byte_1E & 1; }
        int getSoundSlot() { return (byte_1E & 0xe) >> 1; }
        int getPriority() { return (byte_1E & 0xf0) >> 4; }
        int getCondition1() { return byte_1F & 0xf; }
        int getCondition2() { return (byte_1F & 0xf0) >> 4; }
        int getConduct() { return byte_20 & 0xf; }
        int getVoicePattern() { return (byte_20 & 0xf0) >> 4; }
    };

    // DQ VI: a record of dq6ds_partytalk_chapterN_index.dat
    struct PARTY_TALK_INDEX {
        unsigned short floor;                   // 0x00
        unsigned short offset;                  // 0x02
        unsigned short size;                    // 0x04

        unsigned short getFloor() { return floor; }
        unsigned short getOffset() { return offset; }
        unsigned short getSize() { return size; }
    };

    struct PartyTalk : PartyTalkData {
        enum CHAPTER_DATA {
            CHAPTER_DATA_1 = 0,
            CHAPTER_DATA_2 = 1,
            CHAPTER_DATA_3 = 2,
            CHAPTER_DATA_4 = 3,
            CHAPTER_DATA_ENDING = 4,
            CHAPTER_DATA_MAX = 5,
        };

        struct FLOOR_INDEX {
            short start;                        // 0x00
            short end;                          // 0x02
        };

        FLOOR_INDEX floorIndex_[CHAPTER_DATA_MAX];      // 0x1AC the records of the current floor
        unsigned char monsterTalkFlag_;                 // 0x1C0 the monsters (player index - 0x17) that talked
        int openYesNoFlag_;                             // 0x1C4 set by MenuYesNo, read and cleared by getOpenYesNoFlag
        short lastRecordNo_;                            // 0x1C8 the talk shown last
        char carriageOutCount_;                         // 0x1CA

        PartyTalk();
        ~PartyTalk();
        static PartyTalk& getSingleton();
        void initialize();
        void setFloorDataIndex();
        void setPartyTalkData();
        void setPartyTalkMessage();
        int getOpenYesNoFlag();                         // DQ VI: reads and clears openYesNoFlag_
        void setOpenYesNo();
        void getPartyTalk();
        void setPickMessage(int chapter, int recordNo);
        void setMessageData(int chapter, int recordNo, int count);
        int checkPriority(int type, int value);
        int checkCondition(int type, int value);
        int checkHaveItem(int itemID);
        void setVoicePattern(int pattern, int playerIndex);
        void setPartyTalkFlag(int chapter, int recordNo);
        int getPlayerVoice(int playerIndex);
        int setupData(CHAPTER_DATA chapter);
        void cleanupData(CHAPTER_DATA chapter);
        PARTY_TALK_RECORD* getPartytalkRecord(CHAPTER_DATA chapter, int index);
        PARTY_TALK_INDEX* getPartytalkRecordIndex(CHAPTER_DATA chapter, int index);
        int checkDisableShowMessage(int message, int chapter);
    };
}
