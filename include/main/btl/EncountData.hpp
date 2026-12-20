#pragma once
#include <globaldefs.h>
#include "GameInfo.hpp"
#include "main/btl/EncountSpecial.hpp"

namespace btl {
    struct EncountData {
        struct MonsterInfo {
            unsigned int rate_;                 // 0x0
            unsigned int monsterIndex_;         // 0x4
            unsigned int countMax_;             // 0x8
        };

        short tileId_;                          // 0x00
        short tileLevel_;                       // 0x02
        short stdTileRate_;                     // 0x04
        short formationId_;                     // 0x06
        short unused_08;                           // 0x08
        short escapeDisable_;                   // 0x0A
        short eventEncount_;                    // 0x0C
        short teamAddEnable_;                   // 0x0E DQ VI
        short sound_;                           // 0x10
        FirstAttack firstAttack_;               // 0x14
        int selectGroup_;                       // 0x18
        MonsterInfo monsterInfo_[14];           // 0x1C
        unsigned int specialRate_;              // 0xC4
        unsigned int specialGroupIndex_;        // 0xC8 (DQ VI: no night-only party, no time zone)
        EncountSpecial encountSpecial_;         // 0xCC
        unsigned short monsterIndex_[4];        // 0xDC
        unsigned short monsterCount_[4];        // 0xE4
        unsigned short monsterGroup_[4];        // 0xEC

        EncountData();
        ~EncountData();
        void setup(int tileId, int flag);           // DQ VI: brew passes the time zone word
        void clear();
        int getSelectMonsterForAnahori();       // DQ VI
        void setupData(int flag);
        void setTileId(int tileId);
        void setTileLevel(int lv);
        int getStdRate();
        FirstAttack getFirstAttack();
        unsigned short getMonsterIndex(int group);
        int getTileLevel();
        bool isTeamAddEnable();
        unsigned short getMonsterCount(int group);
        void setupFirstAttack(int playerBonus, int monsterBonus);   // DQ VI: extra chances out of 32
        void selectGroup();
        void selectSpecialParty();
        void selectOneGroup();
        void selectMultiGroup();
        int selectAE_GroupCount();
        int selectA_E();
        bool selectAE_Add(int group, int groupMax);
        int getEncountTileIdForPlayerLevel(int level);
        int getRandomTileID(int min, int max);
        void setTeamAddEnable(bool flag);
        void setEventEncount(bool flag);
    };

    unsigned char getRandArrayIndex(unsigned char* ary, unsigned char count);
}
