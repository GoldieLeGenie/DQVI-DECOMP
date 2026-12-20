#pragma once
#include <globaldefs.h>

namespace cmn {
    // DQ VI (iOS PartyTalkData): the state of the party talk, base of PartyTalk
    struct PartyTalkData {
        static const int MESSAGE_COUNT_MAX = 10;
        static const int YES_NO_COUNT = 3;
        static const int FLOOR_RECORD_COUNT_MAX = 30;
        static const int PRE_MESSAGE_COUNT_MAX = 16;
        static const int ADD_PLAYER_COUNT_MAX = 4;

        struct TALK_DATA {
            int mesSoundIndex_[MESSAGE_COUNT_MAX];      // 0x00
            int message_[MESSAGE_COUNT_MAX];            // 0x28
            char yesnoCount_[YES_NO_COUNT];             // 0x50
            int record_;                                // 0x54
            short recordNo_;                            // 0x58 setRecordNo
            char mesCount_;                             // 0x5A
            char messageType_;                          // 0x5B
        };

        // a talk of the current floor; sortFloorRecord puts the flagged ones first, then the least used
        struct FLOOR_RECORD {
            int flag_;                                  // 0x00
            short recordNo_;                            // 0x04 -1: free
            char count_;                                // 0x06 times the talk was shown
            char floor_;                                // 0x07

            FLOOR_RECORD& operator=(const FLOOR_RECORD& r)
            {
                flag_ = r.flag_;
                recordNo_ = r.recordNo_;
                count_ = r.count_;
                floor_ = r.floor_;
                return *this;
            }

            void clear()
            {
                flag_ = 0;
                recordNo_ = -1;
                count_ = 0;
                floor_ = 0;
            }
        };

        TALK_DATA talkData_;                            // 0x000
        FLOOR_RECORD floorRecord_[FLOOR_RECORD_COUNT_MAX]; // 0x05C
        char floorRecordCount_;                         // 0x14C
        int battleReturn_;                                    // 0x150 cleared by setExitNo; when 0 setExitNo sets intoFloor_
        int intoFloor_;                                 // 0x154
        int preMessage_[PRE_MESSAGE_COUNT_MAX];         // 0x158
        int lastExit_;                                  // 0x198
        int treasureUid_;                               // 0x19C
        short prevItem_;                                // 0x1A0
        short useItem_;                                 // 0x1A2
        char player_[ADD_PLAYER_COUNT_MAX];             // 0x1A4
        char addPlayerCount_;                           // 0x1A8
        char preMessageCount_;                          // 0x1A9
        char unused_1aa[2];                                // 0x1AA (MWCC would put the PartyTalk fields here otherwise)

        PartyTalkData();
        ~PartyTalkData();
        void initialize();
        void initializeTalkData();
        void resetPreMessage();
        void resetPartyTalk();
        void resetWalkPartyTalk();
        void setPreMessageNo(int mesNo);
        void setExitNo(int exitNo);
        void setPreItem(int itemID);
        void setUseItem(int itemID);
        void setTreasureUid(int uid);
        void setAddPlayer(int playerIndex);
        void initializeFloorRecordData(int floor);
        void setFloorRecordData(int recordNo, int count, int floor, int flag);
        void sortFloorRecord();
        void setRecordNo(short recordNo);
        int isPreMessageNo(int mesNo);
    };
}
