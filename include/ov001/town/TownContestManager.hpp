#pragma once
#include <globaldefs.h>

namespace twn {
    // best dresser contest: the entries (data in status::g_ContestData)
    struct TownContestCharacter {
        TownContestCharacter();
        ~TownContestCharacter();
        void setupCharacter(int entry);
        int getCgNo(int index);
        int getNameNo(int index);
        int getMessageNo(int index);
        void setupCharacterCgNo(int entry, char* used);
        void setupCharacterName(char* used);
        void setupCharacterMessage(int index, int limitation);
        void setupRandomJudge(int limitation);
        int getRandomJudgeCgNo();
        int getRandomJudgeMessage(bool flag);
    };

    // best dresser contest: the judgement of the player's character
    struct TownContestJudgement {
        TownContestJudgement();
        ~TownContestJudgement();
        void setPlayerIndex(int playerIndex);
        int getPlayerPoint(bool bonus);
        int getNpcPoint();
        int isPlayerWin();
        int getWinnerNpc();
        int getBonusEquip(int index);
        int getBonusEquipCount();
        int getBonusPoint();
        int isEquipTie();
        bool isEquipPlatinum();
        void checkEquipPoint();
    };

    // best dresser contest manager (singleton in ov001)
    struct TownContestManager {
        TownContestCharacter character_;            // 0x00
        TownContestJudgement judgement_;            // 0x01

        TownContestManager();
        ~TownContestManager();
        static TownContestManager& getSingleton();
        void setContestPlayer(int playerIndex);
        int getContestPlayer();
        void setupContestCharacter(int entry);
        int getAdjudicator();
        int getAdjudicatorMessage(int index);
        int getAdjudicatorMessageCount();
        int getContestRank();
        int getContestLimitation(bool entry);       // 0: anyone, 1: men only, 2: women only, 3: monsters only
        bool isWinner(int index);
        int getWinnerNo();
        int getWinnerPoint();
        int getContestPrize();
        int getOtherContestMacro();
        void setAdjudicator();
        void setAdjudicatorMessage();
        int getCgNo(int index);                     // inline
        int getNameNo(int index);                   // inline
        int getMessageNo(int index);                // inline
    };
}
