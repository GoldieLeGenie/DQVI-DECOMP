#pragma once
#include <globaldefs.h>
#include "main/dss/DssUtils.hpp"

namespace dq6 {
    enum CHAPTER_NO {
        CHAPTER_DEBUG = 0,
        CHAPTER_YOUNENKI = 1,
        CHAPTER_SEINENKI = 2,
        CHAPTER_SOUNENKI = 3,
        CHAPTER_OPENING = 4,
        CHAPTER_ENDING = 5,
        CHAPTER_DEMO = 6,
    };
}

namespace status {
    struct StoryStatus {
        static const int FLAG_DAMA_VISITED = 0x1;
        static const int FLAG_USE_BANK = 0x2;
        static const int FLAG_LUIDA_VISITED = 0x4;
        static const int FLAG_LUIDA_LEAVE_EXPLAINED = 0x8;
        static const int FLAG_CHANGE_NAME_VISITED = 0x10;
        static const int FLAG_GET_MEDAL = 0x20;

        dss::Flag flag_;                        // 0x00
        int chapter_;                           // 0x04 (getRuraIndex tests it against 3)
        char heroName_[26];                     // 0x08 setDefaultHeroName
        short heroEquip_[9];                        // 0x22 initialize sets the first one to 1

        StoryStatus();
        ~StoryStatus();
        void initialize();
        void setDamaVisited(int flag);              // DQ VI: flag 0x01, the Dharma temple was visited (jobs open)
        bool isDamaVisited();
        void setUseBank(bool flag);                 // flag 0x02: the bank was used once
        bool isUseBank();
        void setLuidaLeaveExplained(bool flag);     // flag 0x08: Luida explained how to bring a member back
        bool isLuidaLeaveExplained();
        void setLuidaVisited(bool flag);            // flag 0x04: Luida greeted the party once
        bool isLuidaVisited();
        void setChangeNameVisited(bool flag);       // flag 0x10: the name change shop greeted the party once
        bool isChangeNameVisited();
        void setMedalFlag(bool flag);
        bool isMedalFlag();
        bool isHeroVisible();                    // area flag 0x81
        bool isHassanVisible();                    // area flag 0xb4
        bool isGetVehicle(int type);                // iOS: dq6::VEHICLE_TYPE
        bool isKeyFlag(int type);                   // iOS: dq6::KEY_TYPE
        bool isChurchLocationStep1();                    // area flag 0x190; chooses the church to return to
        bool isChurchLocationStep2();                    // area flag 0x1a2
        bool isChurchLocationStep3();                    // area flag 0x1af
        bool isJobOpened();                    // area flag 0x267: the status job page is shown (also once Dama is visited)
        int getContestRank();                       // 1 to 8 (area flags 0x209 to 0x20f)
        bool isFieldChange(int type);               // iOS: dq6::FIELD_CHANGE_TYPE
        bool isChurchTalkInMap259();                    // area flag 0x242
        void setDefaultHeroName(char* name);
    };

    extern StoryStatus g_Story;
}
