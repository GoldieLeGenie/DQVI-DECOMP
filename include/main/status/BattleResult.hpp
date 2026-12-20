#pragma once
#include <globaldefs.h>
#include "main/dss/DssUtils.hpp"

namespace status {
    struct BattleResult {
        struct Result {
            unsigned short monsterCount_;       // 0x0
            unsigned short itemCount_;          // 0x2
            unsigned char level_;               // 0x4
        };
        Result result_[197];                    // 0x000 DQ VI: 197 monsters (DQ V 202)
        dss::FlagArray<197> encountFlag_;       // 0x4A0
        int playerVictory_;                     // 0x4BC
        int playerDemolition_;                  // 0x4C0
        int playerDemolitionMessage_;           // 0x4C4
        int disablePlayerDemolition_;           // 0x4C8
        int battleTurnCount_;                   // 0x4CC
        int battleExecute_;                     // 0x4D0
        int demolitionPartyTalk_;               // 0x4D4
        int firstAttack_;                       // 0x4D8

        BattleResult();
        ~BattleResult();
        void initialize();
        void addMonsterCount(int index);
        unsigned short getMonsterCount(int index);
        void setMonsterCount(int index, unsigned short count);
        unsigned short getMonsterItemCount(int index);
        void setMonsterItemCount(int index, unsigned short count);
        unsigned char getMonsterLevel(int index);
        void setMonsterLevel(int index, unsigned char level);
        void addMonsterItemCount(int index);
        unsigned int getMonsterExp(int index);
        unsigned int getMonsterGold(int index);
        void regenesisMonsterLevel(int index, unsigned char level);
        void setMonsterEncount(unsigned int index, bool flag);
        bool isMonsterEncount(unsigned int index);
        int getMonsterEncountCount();
        unsigned int getMonsterTotalExp(int index);
        unsigned int getMonsterTotalGold(int index);
        short getMonsterItemIndex(int index);
        int getMonsterIndex(int index);
        int getMonsterFriendly(int index);
        int getMonsterBookIndex(int monsterIndex);
        void setPlayerDemolition(bool flag);
        int isPlayerDemolition();
        void setDisablePlayerDemolition(int flag);
        int isDisablePlayerDemolition();
        void setDisableChurchMessage(int flag);
        int isDisableChurchMessage();
        void setDemolitionPartyTalk(bool flag);
        void setPlayerVictory(bool flag);
        int isPlayerVictory();
        void setBattleTurnCount(int count);
        int getBattleTurnCount();
        int isDemolitionPartyTalk();
    };

    extern BattleResult g_BattleResult;
}
